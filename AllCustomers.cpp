#include "AllCustomers.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// format phone as ###-###-####
static string FormatPhone(const string& p) {
    string digits;
    for (char c : p)
        if (isdigit(c)) digits.push_back(c);

    if (digits.length() != 10)
        return p;

    return digits.substr(0, 3) + "-" +
        digits.substr(3, 3) + "-" +
        digits.substr(6, 4);
}

// normalize words
static string NormalizeWord(const string& s) {
    if (s.empty()) return s;
    string out = s;
    out[0] = toupper(out[0]);
    for (size_t i = 1; i < out.length(); i++)
        out[i] = tolower(out[i]);
    return out;
}

// constructor
AllCustomers::AllCustomers() {
    nextAccountNumber = 600;
}

// destructor
AllCustomers::~AllCustomers() {
    // vector cleans itself
}

// load customers from CSV
bool AllCustomers::LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    customers.clear();
    string line;

    // skip header
    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Customer c;

        getline(ss, c.firstName, ',');
        getline(ss, c.lastName, ',');
        getline(ss, c.businessName, ',');
        getline(ss, c.accountNumber, ',');
        getline(ss, c.streetAddress, ',');
        getline(ss, c.city, ',');
        getline(ss, c.state, ',');
        getline(ss, c.zipCode, ',');
        getline(ss, c.phoneNumber, ',');
        getline(ss, c.email, ',');

        c.firstName = NormalizeWord(c.firstName);
        c.lastName = NormalizeWord(c.lastName);
        c.businessName = NormalizeWord(c.businessName);
        c.city = NormalizeWord(c.city);
        c.state = NormalizeWord(c.state);
        c.phoneNumber = FormatPhone(c.phoneNumber);

        customers.push_back(c);
    }

    return true;
}

// save customers to CSV
bool AllCustomers::SaveToFile(const string& filename) const {
    string finalName = filename;
    if (finalName.find('.') == string::npos)
        finalName += ".csv";

    ofstream out(finalName);
    if (!out.is_open()) return false;

    out << "firstName,lastName,businessName,accountNumber,street,city,state,zip,phone,email\n";

    for (const auto& c : customers) {
        out << c.firstName << ","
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

    return true;
}

// add customer
void AllCustomers::AddCustomer(const Customer& c) {
    customers.push_back(c);
}

// recursive add
void AllCustomers::AddCustomersRecursive() {
    Customer c;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "First name: ";
    getline(cin, c.firstName);
    c.firstName = NormalizeWord(c.firstName);

    cout << "Last name: ";
    getline(cin, c.lastName);
    c.lastName = NormalizeWord(c.lastName);

    cout << "Business name: ";
    getline(cin, c.businessName);
    c.businessName = NormalizeWord(c.businessName);

    c.accountNumber = GenerateAccountNumber();

    cout << "Street address: ";
    getline(cin, c.streetAddress);

    cout << "City: ";
    getline(cin, c.city);
    c.city = NormalizeWord(c.city);

    cout << "State: ";
    getline(cin, c.state);
    c.state = NormalizeWord(c.state);

    cout << "Zip code: ";
    getline(cin, c.zipCode);

    cout << "Phone: ";
    getline(cin, c.phoneNumber);
    c.phoneNumber = FormatPhone(c.phoneNumber);

    cout << "Email: ";
    getline(cin, c.email);

    customers.push_back(c);

    cout << "Add another customer? (1 yes, 0 no)\n";
    int again;
    cin >> again;

    if (again == 1)
        AddCustomersRecursive();
}

// generate account number
string AllCustomers::GenerateAccountNumber() {
    nextAccountNumber++;
    return to_string(nextAccountNumber);
}

// interactive update
void AllCustomers::UpdateCustomerInteractive(size_t index) {
    if (index >= customers.size()) return;

    Customer& c = customers[index];
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nEditing Customer:\n";
    cout << c.firstName << " " << c.lastName << "\n\n";

    cout << "1. Edit customer\n";
    cout << "2. Delete customer\n";
    cout << "0. Cancel\n";

    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (choice == 2) {
        cout << "\nAre you sure you want to delete this customer? (1 yes, 0 no)\n";
        int confirm;
        cin >> confirm;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (confirm == 1) {
            customers.erase(customers.begin() + index);
            cout << "Customer deleted.\n";
        }
        return;
    }

    if (choice != 1)
        return;

    auto prompt = [&](const string& label, string& field) {
        cout << label << " [" << field << "]: ";
        string temp;
        getline(cin, temp);
        if (!temp.empty())
            field = temp;
        };

    prompt("First name", c.firstName);
    prompt("Last name", c.lastName);
    prompt("Business", c.businessName);
    prompt("Street", c.streetAddress);
    prompt("City", c.city);
    prompt("State", c.state);
    prompt("Zip", c.zipCode);
    prompt("Phone", c.phoneNumber);
    prompt("Email", c.email);

    c.firstName = NormalizeWord(c.firstName);
    c.lastName = NormalizeWord(c.lastName);
    c.city = NormalizeWord(c.city);
    c.state = NormalizeWord(c.state);
    c.phoneNumber = FormatPhone(c.phoneNumber);
}


// delete customer
void AllCustomers::DeleteCustomer(size_t index) {
    if (index < customers.size())
        customers.erase(customers.begin() + index);
}

// getters
const Customer& AllCustomers::GetCustomerAt(size_t index) const {
    return customers[index];
}

Customer& AllCustomers::GetCustomerAt(size_t index) {
    return customers[index];
}

// find by account
int AllCustomers::FindByAccount(const string& acct) const {
    for (size_t i = 0; i < customers.size(); i++) {
        if (customers[i].accountNumber == acct)
            return (int)i;
    }
    return -1;
}

// print customers
void AllCustomers::PrintAll() const {
    if (customers.empty()) {
        cout << "No customers available.\n";
        return;
    }

    cout << left;
    cout << "\n#   "
        << setw(15) << "Last Name"
        << setw(15) << "First Name"
        << setw(30) << "Business"
        << setw(18) << "City"
        << setw(8) << "State"
        << setw(8) << "Zip"
        << setw(8) << "Acct"
        << setw(16) << "Phone"
        << "\n";

    cout << string(120, '-') << "\n";

    for (size_t i = 0; i < customers.size(); i++) {
        const auto& c = customers[i];
        cout << setw(4) << (i + 1)
            << setw(15) << c.lastName
            << setw(15) << c.firstName
            << setw(30) << c.businessName
            << setw(18) << c.city
            << setw(8) << c.state
            << setw(8) << c.zipCode
            << setw(8) << c.accountNumber
            << setw(16) << c.phoneNumber
            << "\n";
    }
}

// sort by name
void AllCustomers::SortByName(bool ascending) {
    sort(customers.begin(), customers.end(),
        [ascending](const Customer& a, const Customer& b) {
            if (a.lastName != b.lastName)
                return ascending ? a.lastName < b.lastName
                : a.lastName > b.lastName;
            return ascending ? a.firstName < b.firstName
                : a.firstName > b.firstName;
        });
}

// sort by business
void AllCustomers::SortByBusiness(bool ascending) {
    sort(customers.begin(), customers.end(),
        [ascending](const Customer& a, const Customer& b) {
            return ascending ? a.businessName < b.businessName
                : a.businessName > b.businessName;
        });
}
