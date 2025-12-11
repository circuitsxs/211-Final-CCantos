#include "AllCustomers.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>

using namespace std;

//adding that trim helper again
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

//Load all customers from CSV
bool AllCustomers::LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File not Found\n";
        return false;
    }

    customers.clear();

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Customer c;

        getline(ss, c.firstName, ',');      c.firstName = Trim(c.firstName);
        getline(ss, c.lastName, ',');       c.lastName = Trim(c.lastName);
        getline(ss, c.businessName, ',');   c.businessName = Trim(c.businessName);
        getline(ss, c.streetAddress, ',');  c.streetAddress = Trim(c.streetAddress);
        getline(ss, c.city, ',');           c.city = Trim(c.city);
        getline(ss, c.state, ',');          c.state = Trim(c.state);
        getline(ss, c.zipCode, ',');        c.zipCode = Trim(c.zipCode);
        getline(ss, c.phoneNumber, ',');    c.phoneNumber = Trim(c.phoneNumber);
        getline(ss, c.email, ',');          c.email = Trim(c.email);
        getline(ss, c.accountNumber, ',');  c.accountNumber = Trim(c.accountNumber);

        customers.push_back(c);
    }

    cout << "Loaded " << customers.size() << " customers.\n";
    return true;
}

//Save all customers to CSV updated with discreet .csv append
bool AllCustomers::SaveToFile(const string& filename) const {
    string finalName = filename;

    if (finalName.find('.') == string::npos) {
        finalName += ".csv";
    }

    ofstream outFile(finalName);

    if (!outFile.is_open()) {
        cout << "Error\n";
        return false;
    }

    for (const auto& c : customers) {
        outFile << c.firstName << ","
            << c.lastName << ","
            << c.businessName << ","
            << c.streetAddress << ","
            << c.city << ","
            << c.state << ","
            << c.zipCode << ","
            << c.phoneNumber << ","
            << c.email << ","
            << c.accountNumber
            << "\n";
    }

    cout << "Customers Saved to: " << finalName << "\n";
    return true;
}

//Print all customers
void AllCustomers::PrintAll() const {
    if (customers.empty()) {
        cout << "No customers found.\n";
        return;
    }

    cout << "\nCustomers\n";
    cout << left
        << setw(4) << "#"
        << setw(20) << "Last Name"
        << setw(20) << "First Name"
        << setw(30) << "Business"
        << setw(18) << "City"
        << setw(8) << "State"
        << setw(8) << "Zip"
        << setw(10) << "Acct"
        << setw(15) << "Phone"
        << "\n";

    cout << string(132, '-') << "\n";

    for (size_t i = 0; i < customers.size(); i++) {
        const auto& c = customers[i];

        cout << left
            << setw(4) << (i + 1)
            << setw(20) << c.lastName
            << setw(20) << c.firstName
            << setw(30) << c.businessName
            << setw(18) << c.city
            << setw(8) << c.state
            << setw(8) << c.zipCode
            << setw(10) << c.accountNumber
            << setw(15) << c.phoneNumber
            << "\n";
    }

    cout << "\n";
}

//Find customer by account number
int AllCustomers::FindByAccount(const string& accountNumber) const {
    for (size_t i = 0; i < customers.size(); i++) {
        if (customers[i].accountNumber == accountNumber) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

//Return reference to customer at index
Customer& AllCustomers::GetCustomerAt(int index) {
    return customers.at(index);
}

const Customer& AllCustomers::GetCustomerAt(int index) const {
    return customers.at(index);
}

//Sort by name
void AllCustomers::SortByName(bool asc) {
    sort(customers.begin(), customers.end(),
        [&](const Customer& a, const Customer& b) {
            return asc ?
                a.lastName < b.lastName :
                a.lastName > b.lastName;
        });
}

//Sort by business name
void AllCustomers::SortByBusiness(bool asc) {
    sort(customers.begin(), customers.end(),
        [&](const Customer& a, const Customer& b) {
            return asc ?
                a.businessName < b.businessName :
                a.businessName > b.businessName;
        });
}

//Delete a customer
void AllCustomers::DeleteCustomer(int index) {
    if (index >= 0 && index < (int)customers.size()) {
        customers.erase(customers.begin() + index);
    }
}

//Add new customers (recursive)
void AllCustomers::AddCustomersRecursive() {
    Customer c;

    cout << "First name: ";
    getline(cin, c.firstName);

    cout << "Last name: ";
    getline(cin, c.lastName);

    cout << "Business name (or leave blank): ";
    getline(cin, c.businessName);

    cout << "Street Address: ";
    getline(cin, c.streetAddress);

    cout << "City: ";
    getline(cin, c.city);

    cout << "State: ";
    getline(cin, c.state);

    cout << "Zip: ";
    getline(cin, c.zipCode);

    cout << "Phone Number: ";
    getline(cin, c.phoneNumber);

    cout << "Email: ";
    getline(cin, c.email);

    cout << "Account Number: ";
    getline(cin, c.accountNumber);

    customers.push_back(c);

    cout << "Add another customer? (1=yes, 0=no): ";
    int again = 0;
    cin >> again;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (again == 1) AddCustomersRecursive();
}

//Update customer info
void AllCustomers::UpdateCustomerInteractive(int index) {
    if (index < 0 || index >= (int)customers.size()) return;

    Customer& c = customers[index];

    cout << "Updating customer: " << c.firstName << " "
        << c.lastName << " (Acct: " << c.accountNumber << ")\n";

    auto updateField = [&](const string& label, string& field) {
        cout << label << " [" << field << "]: ";
        string input;
        getline(cin, input);
        if (!input.empty()) field = input;
        };

    updateField("First Name", c.firstName);
    updateField("Last Name", c.lastName);
    updateField("Business", c.businessName);
    updateField("Street", c.streetAddress);
    updateField("City", c.city);
    updateField("State", c.state);
    updateField("Zip", c.zipCode);
    updateField("Phone", c.phoneNumber);
    updateField("Email", c.email);

    cout << "Customer updated successfully.\n";
}

int AllCustomers::GetCount() const {
    return customers.size();
}
