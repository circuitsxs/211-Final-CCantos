#include "AllCustomers.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
using namespace std;

//not a part of the class but a local utility
// trim helper 
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

// format phone as ###-###-####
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

// capitalize first letter, lowercase rest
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
	// not needed for vector
}

// load customers from CSV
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
		// ORDER MUST MATCH SAVE FORMAT 
        getline(ss, c.firstName, ',');     c.firstName = NormalizeWord(Trim(c.firstName));
        getline(ss, c.lastName, ',');      c.lastName = NormalizeWord(Trim(c.lastName));
        getline(ss, c.businessName, ',');  c.businessName = NormalizeWord(Trim(c.businessName));
        getline(ss, c.accountNumber, ','); c.accountNumber = Trim(c.accountNumber);
        getline(ss, c.streetAddress, ','); c.streetAddress = Trim(c.streetAddress);
        getline(ss, c.city, ',');          c.city = NormalizeWord(Trim(c.city));
        getline(ss, c.state, ',');         c.state = NormalizeWord(Trim(c.state));
        getline(ss, c.zipCode, ',');       c.zipCode = Trim(c.zipCode);

        getline(ss, c.phoneNumber, ',');
        c.phoneNumber = FormatPhone(Trim(c.phoneNumber));

        getline(ss, c.email, ',');         c.email = Trim(c.email);

        customers.push_back(c);
    }

    file.close();
    return true;
}

// save customers to CSV
bool AllCustomers::SaveToFile(const string& filename) const {
	//this will add .csv if no extension provided
    string finalName = filename;
    if (finalName.find('.') == string::npos)
        finalName += ".csv";

    ofstream outFile(finalName);
    if (!outFile.is_open()) {
        cout << "Error opening file for write.\n";
        return false;
    }
	// ORDER MUST MATCH LOAD FORMAT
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
    return true;
}

// add customer
void AllCustomers::AddCustomer(const Customer& c) {
    customers.push_back(c);
}

// recursive add
void AllCustomers::AddCustomersRecursive() {

    Customer c;
	// input with length limits
    auto getline_limit = [&](string& field, size_t maxLen = 40) {
        getline(cin, field);
        if (field.length() > maxLen) field = field.substr(0, maxLen);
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
	//this will extract digits only
    string digits;
    for (char ch : rawPhone)
        if (isdigit(ch)) digits += ch;
    if (digits.length() > 10)
        digits = digits.substr(0, 10);

    c.phoneNumber = FormatPhone(digits);

    cout << "Email: ";
    getline_limit(c.email, 60);

    customers.push_back(c);

    cout << "Add another customer? (1 = yes, 0 = no): ";
    int again;
    cin >> again;

    if (again == 1)
        AddCustomersRecursive();
}

// generate next account #
string AllCustomers::GenerateAccountNumber() {
    nextAccountNumber++;
    return to_string(nextAccountNumber);
}

// update whole record
void AllCustomers::UpdateCustomer(size_t index, const Customer& updated) {
    if (index < customers.size())
        customers[index] = updated;
}

// interactive update
void AllCustomers::UpdateCustomerInteractive(size_t index) {

    if (index >= customers.size()) return;
    Customer& c = customers[index];

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

	//this lambda will prompt for each field
    auto prompt = [&](const string& label, string& field, size_t maxLen = 40, bool phone = false) {
        cout << label << " [" << field << "]: ";
        string temp;
        getline(cin, temp);

        if (temp.empty()) return;

        if (temp.length() > maxLen)
            temp = temp.substr(0, maxLen);
		// special handling for phone numbers
        if (phone) {
            string digits;
            for (char ch : temp)
                if (isdigit(ch)) digits += ch;
            if (digits.length() > 10)
                digits = digits.substr(0, 10);
            field = FormatPhone(digits);
        }
        else {
            field = NormalizeWord(temp);
        }
        };
	// prompt for each field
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

// getters
const Customer& AllCustomers::GetCustomerAt(size_t index) const {
    return customers[index];
}

Customer& AllCustomers::GetCustomerAt(size_t index) {
    return customers[index];
}

// find by account #
int AllCustomers::FindByAccount(const string& acct) const {
    for (size_t i = 0; i < customers.size(); i++) {
        if (customers[i].accountNumber == acct)
            return (int)i;
    }
    return -1;
}

// print all customers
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
