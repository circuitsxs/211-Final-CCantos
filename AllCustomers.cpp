#include "AllCustomers.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
using namespace std;


//so basically these are helper functions - they are not a part of the class they are local utilties.
//this includes trim, that removes whitespace from the start and end of a string  formatphone formats a phone number to standard 123-456-7890
// normalizeword capitalizes the first letter of a word and makes the rest lowercase
// trim whitespace
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

// format phone # as 123-456-7890
static string FormatPhone(const string& s) {
    string digits;
    for (char c : s)
        if (isdigit(c)) digits += c;
    if (digits.length() != 10)
        return s;
    return digits.substr(0, 3) + "-" +
        digits.substr(3, 3) + "-" +
        digits.substr(6, 4);
}

// fix capitalization on names, cities, states
static string NormalizeWord(const string& s) {
    if (s.empty()) return s;
    string out = s;
    out[0] = toupper(out[0]);
    for (size_t i = 1; i < out.length(); i++)
        out[i] = tolower(out[i]);
    return out;
}



// constructor - this intilaizes my account numbers starting at 600 so that i can feel like im not starting from 0 or 1- 
//i ended up making selections via index instead of account number so this is less relevant now but still good to have. 

AllCustomers::AllCustomers() {
    nextAccountNumber = 600;
}

// load customers from CSV  - this was a cool exercise I never used a csv file before so this was a good learning experience. the fromat overall was better
//here i incorperated trimming text fields to remove whitespace, normalizing words for proper capitalization, and formatting phone numbers. 
// i also push the customers into a vector for storage.

bool AllCustomers::LoadFromFile(const string& filename) {

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Customers file not found.\n";
        return false;
    }

    customers.clear();
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Customer c;

        getline(ss, c.firstName, ',');     c.firstName = Trim(c.firstName);
        getline(ss, c.lastName, ',');      c.lastName = Trim(c.lastName);
        getline(ss, c.businessName, ',');  c.businessName = Trim(c.businessName);
        getline(ss, c.accountNumber, ','); c.accountNumber = Trim(c.accountNumber);
        getline(ss, c.streetAddress, ','); c.streetAddress = Trim(c.streetAddress);

        getline(ss, c.city, ',');
        c.city = NormalizeWord(Trim(c.city));

        getline(ss, c.state, ',');
        c.state = NormalizeWord(Trim(c.state));

        getline(ss, c.zipCode, ',');       c.zipCode = Trim(c.zipCode);

        getline(ss, c.phoneNumber, ',');
        c.phoneNumber = FormatPhone(Trim(c.phoneNumber));

        getline(ss, c.email, ',');         c.email = Trim(c.email);

        customers.push_back(c);
    }

    file.close();
    return true;
}

// save customers to CSV - this saves the customers in the same format as loading them. it also appends .csv if no extension is provided.  
bool AllCustomers::SaveToFile(const string& filename) const {

    string finalName = filename;
    if (finalName.find('.') == string::npos)
        finalName += ".csv";

    ofstream outFile(finalName);
    if (!outFile.is_open()) {
        cout << "Error opening file for write.\n";
        return false;
    }

    for (const auto& c : customers) {
        outFile << c.firstName << ","
            << c.lastName << ","
            << c.businessName << ","
            << c.accountNumber << ","
            << c.streetAddress << ","
            << c.city << ","
            << c.state << ","
            << c.zipCode << ","
            << FormatPhone(c.phoneNumber) << ","
            << c.email << "\n";
    }

    outFile.close();
    cout << "Customers Saved to: " << finalName << "\n";
    return true;
}

// add new customer to vector
void AllCustomers::AddCustomer(const Customer& c) {
    customers.push_back(c);
}

// add customers recursively - originally added to meet the assignment but ended up a heavily modfied fucntion. i added input length limits, normalization of names and cities, and phone number formatting.
void AllCustomers::AddCustomersRecursive() {
    Customer c;

    auto getline_limit = [&](string& field, size_t maxLen = 40) {
        getline(cin, field);
        if (field.length() > maxLen)
            field = field.substr(0, maxLen);
        };

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "First name: ";
    getline_limit(c.firstName);
    c.firstName = NormalizeWord(c.firstName);

    cout << "Last name: ";
    getline_limit(c.lastName);
    c.lastName = NormalizeWord(c.lastName);

    cout << "Business name (or leave blank): ";
    getline_limit(c.businessName);
    if (!c.businessName.empty())
        c.businessName = NormalizeWord(c.businessName);

    c.accountNumber = GenerateAccountNumber();

    cout << "Street Address: ";
    getline_limit(c.streetAddress);

    cout << "City: ";
    getline_limit(c.city);
    c.city = NormalizeWord(c.city);

    cout << "State: ";
    getline_limit(c.state, 2);
    c.state = NormalizeWord(c.state);

    cout << "Zip: ";
    getline_limit(c.zipCode, 10);

    cout << "Phone: ";
    string rawPhone;
    getline(cin, rawPhone);

    {
        string digits;
        for (char ch : rawPhone)
            if (isdigit(ch)) digits += ch;
        if (digits.length() > 10)
            digits = digits.substr(0, 10);
        c.phoneNumber = FormatPhone(digits);
    }

    cout << "Email: ";
    getline_limit(c.email, 60);

    customers.push_back(c);

    cout << "Add another customer? (1 = yes, 0 = no): ";
    int again;
    cin >> again;

    if (again == 1)
        AddCustomersRecursive();
}

// generate sequential account #  
// //was going to use this for customer selection but ended up using index selection instead. kept it anyway.
string AllCustomers::GenerateAccountNumber() {
    nextAccountNumber++;
    return to_string(nextAccountNumber);
}

// update whole customer record
void AllCustomers::UpdateCustomer(size_t index, const Customer& updated) {
    if (index < customers.size())
        customers[index] = updated;
}

// update customer interactively
//added if user input is empty, the field remains unchanged- very useful feature recommended by chatgpt for usability

void AllCustomers::UpdateCustomerInteractive(size_t index) {

    if (index >= customers.size()) return;
    Customer& c = customers[index];

    cout << "Updating customer: "
        << c.firstName << " " << c.lastName
        << " (Acct: " << c.accountNumber << ")\n";

    auto prompt = [&](const string& label, string& field,
        size_t maxLen = 40, bool formatPhone = false) {

            cout << label << " [" << field << "]: ";
            string temp;
            getline(cin, temp);

            if (!temp.empty()) {
                if (temp.length() > maxLen)
                    temp = temp.substr(0, maxLen);

                if (formatPhone) {
                    string digits;
                    for (char ch : temp)
                        if (isdigit(ch)) digits += ch;
                    if (digits.length() > 10)
                        digits = digits.substr(0, 10);
                    field = FormatPhone(digits);
                }
                else {
                    field = temp;
                }
            }
        };

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    prompt("First Name", c.firstName);
    prompt("Last Name", c.lastName);
    prompt("Business", c.businessName);
    prompt("Street", c.streetAddress);
    prompt("City", c.city);
    prompt("State", c.state, 2);
    prompt("Zip", c.zipCode, 10);
    prompt("Phone", c.phoneNumber, 20, true);
    prompt("Email", c.email, 60);

    cout << "Customer updated successfully.\n";
}

// delete customer
void AllCustomers::DeleteCustomer(size_t index) {
    if (index < customers.size())
        customers.erase(customers.begin() + index);
}

// get specific customer
const Customer& AllCustomers::GetCustomerAt(size_t index) const {
    return customers[index];
}

Customer& AllCustomers::GetCustomerAt(size_t index) {
    return customers[index];
}

// find customer by account number
int AllCustomers::FindByAccount(const string& acct) const {
    for (size_t i = 0; i < customers.size(); i++) {
        if (customers[i].accountNumber == acct)
            return (int)i;
    }
    return -1;
}

// print customer table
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

    cout << string(140, '-') << "\n";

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
            << setw(15) << FormatPhone(c.phoneNumber)
            << "\n";
    }

    cout << "\n";
}

// sort by name
void AllCustomers::SortByName(bool ascending) {
    sort(customers.begin(), customers.end(),
        [ascending](const Customer& a, const Customer& b) {

            if (a.lastName != b.lastName)
                return ascending ? (a.lastName < b.lastName)
                : (a.lastName > b.lastName);

            return ascending ? (a.firstName < b.firstName)
                : (a.firstName > b.firstName);
        });
}

// sort by business
void AllCustomers::SortByBusiness(bool ascending) {
    sort(customers.begin(), customers.end(),
        [ascending](const Customer& a, const Customer& b) {
            return ascending ? (a.businessName < b.businessName)
                : (a.businessName > b.businessName);
        });
}
