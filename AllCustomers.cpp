#include "AllCustomers.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>

using namespace std;

//adding a trim helper 
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
} //this will remove leading and trailing spaces from the csv

AllCustomers::AllCustomers() {
    nextAccountNumber = 617; //starting here so that customers dont realize im starting out
    LoadFromFile("customers.csv");
      
}
//to get new account numbers
string AllCustomers::GenerateAccountNumber() {
    return to_string(nextAccountNumber++);
}
//load from the file this is my first experience with csv
bool AllCustomers::LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "file not found.\n";
        return false;
    }

    customers.clear(); //to erase all customers
    string line;

    while (getline(file, line)) {
        if (line.empty()) 
            continue;

        stringstream ss(line); //cleaned this up to prevent overflow/spaces
        Customer c;

        getline(ss, c.firstName, ',');      c.firstName = Trim(c.firstName);
        getline(ss, c.lastName, ',');       c.lastName = Trim(c.lastName);
        getline(ss, c.businessName, ',');   c.businessName = Trim(c.businessName);
        getline(ss, c.accountNumber, ',');  c.accountNumber = Trim(c.accountNumber);
        getline(ss, c.streetAddress, ',');  c.streetAddress = Trim(c.streetAddress);
        getline(ss, c.city, ',');           c.city = Trim(c.city);
        getline(ss, c.state, ',');          c.state = Trim(c.state);
        getline(ss, c.zipCode, ',');        c.zipCode = Trim(c.zipCode);
        getline(ss, c.phoneNumber, ',');    c.phoneNumber = Trim(c.phoneNumber);
        getline(ss, c.email, ',');          c.email = Trim(c.email);

        customers.push_back(c);

        //update nextAccountNumber
        if (!c.accountNumber.empty()) {
            int acct = stoi(c.accountNumber);
            if (acct >= nextAccountNumber)
                nextAccountNumber = acct + 1;
        }
    }

    return true;
}

//save csv
bool AllCustomers::SaveToFile(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error";
        return false;
    }

    for (const auto& c : customers) {
        file << c.firstName << ","
            << c.lastName << ","
            << c.businessName << ","
            << c.accountNumber << ","
            << c.streetAddress << ","
            << c.city << ","
            << c.state << ","
            << c.zipCode << ","
            << c.phoneNumber << ","
            << c.email << "\n";
    }

    cout << "Customers Saved to: " << filename << "\n";
    return true;
}

void AllCustomers::PrintAll() const {
    if (customers.empty()) {
        cout << "No customers found.\n";
        return;
    }

    cout << "\nCustomers\n";
    cout << left
        
        << setw(20) << "Last Name"
        << setw(20) << "First Name"
        << setw(30) << "Business"
        << setw(8) << "Acct"
        << setw(18) << "City"
        << setw(8) << "State"
        << setw(15) << "Phone"
        << "\n";

    cout << string(130, '-') << "\n";

    for (size_t i = 0; i < customers.size(); i++) {
        const auto& c = customers[i];

        cout << left
            
            << setw(20) << c.lastName
            << setw(20) << c.firstName
            << setw(30) << c.businessName
            << setw(8) << c.accountNumber
            << setw(18) << c.city
            << setw(8) << c.state
            << setw(15) << c.phoneNumber
            << "\n";
    }

    cout << "\n";
}
// sort
void AllCustomers::SortByName(bool ascending) {
    int n = customers.size();

        for (int i = 0; i < n - 1; ++i) {
            int indexSmallest = i;

            for (int j = i + 1; j < n; ++j) {

                bool shouldSwap = false;

                //This will Compare last names
                if (customers[j].lastName != customers[indexSmallest].lastName) {
                    if (ascending) {
                        if (customers[j].lastName < customers[indexSmallest].lastName)
                            shouldSwap = true;
                    }
                    else {
                        if (customers[j].lastName > customers[indexSmallest].lastName)
                            shouldSwap = true;
                    }
                }
                else {
                    //If the last names equal then compare first names instead
                    if (customers[j].firstName != customers[indexSmallest].firstName) {
                        if (ascending) {
                            if (customers[j].firstName < customers[indexSmallest].firstName)
                                shouldSwap = true;
                        }
                        else {
                            if (customers[j].firstName > customers[indexSmallest].firstName)
                                shouldSwap = true;
                        }
                    }
                    else {
                        //If the first names equal then compare business names
                        if (ascending) {
                            if (customers[j].businessName < customers[indexSmallest].businessName)
                                shouldSwap = true;
                        }
                        else {
                            if (customers[j].businessName > customers[indexSmallest].businessName)
                                shouldSwap = true;
                        }
                    }
                }

                if (shouldSwap) {
                    indexSmallest = j;
                }
            }

            //This will Swap customers[i] and customers[indexSmallest]
            if (indexSmallest != i) {
                Customer temp = customers[i];
                customers[i] = customers[indexSmallest];
                customers[indexSmallest] = temp;
            }
        }
 }


//chatgpt recommended this to get the customer object 
const Customer& AllCustomers::GetCustomerAt(size_t index) const {
    return customers.at(index);
}

Customer& AllCustomers::GetCustomerAt(size_t index) {
    return customers.at(index);
}
//adds customer
void AllCustomers::AddCustomer(const Customer& c) {
    //assigns the account number automatically using nextAccountNumber
    Customer newC = c;
    newC.accountNumber = GenerateAccountNumber();
    customers.push_back(newC);
}
//update custmer update tonight
void AllCustomers::UpdateCustomerInteractive(size_t index) {
    if (index >= customers.size()) return;

    Customer& c = customers[index];

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nUpdating customer: "
        << c.firstName << " " << c.lastName
        << " (Acct: " << c.accountNumber << ")\n";

    auto editField = [&](const string& fieldName, string& fieldValue, size_t maxLen = 40) {
        cout << fieldName << " [" << fieldValue << "]: ";
        string input;
        getline(cin, input);
        if (!input.empty()) {
            if (input.length() > maxLen) {
                cout << "**Trimmed to " << maxLen << " chars**\n";
                input = input.substr(0, maxLen);
            }
            fieldValue = input;
        }
        };

    editField("First Name", c.firstName);
    editField("Last Name", c.lastName);
    editField("Business", c.businessName, 60);
    editField("Street", c.streetAddress, 60);
    editField("City", c.city);
    editField("State", c.state, 2);
    editField("Zip", c.zipCode, 10);
    editField("Phone", c.phoneNumber, 15);
    editField("Email", c.email, 60);

    cout << "\nCustomer updated successfully.\n";
}
//deletes custmer
void AllCustomers::DeleteCustomer(size_t index) {
    if (index < customers.size()) {
        customers.erase(customers.begin() + index);
    }
}
//find by account number - do i really need this?
int AllCustomers::FindByAccount(const string& accountNumber) const {
    for (size_t i = 0; i < customers.size(); ++i) {
        if (customers[i].accountNumber == accountNumber) {
            return static_cast<int>(i);
        }
    }
    return -1;
}
//recursive experiment
void AllCustomers::AddCustomersRecursive() {
    Customer c;

    cout << "First name: ";
    cin >> c.firstName;

    cout << "Last name: ";
    cin >> c.lastName;

    // clear leftover newline before getline
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Business name (or leave blank): ";
    getline(cin, c.businessName);

    cout << "Phone number: ";
    cin >> c.phoneNumber;

    cout << "Email: ";
    cin >> c.email;

    // Generate correct account #
    c.accountNumber = GenerateAccountNumber();
    customers.push_back(c);

    cout << "Add another customer? (1 = yes, 0 = no): ";
    int again = 0;
    cin >> again;

    if (again == 1)
        AddCustomersRecursive();
}
