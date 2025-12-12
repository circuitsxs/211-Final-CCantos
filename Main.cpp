#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include "AllCustomers.h"
#include "AllPurchases.h"

using namespace std;

// prototypes
int GetValidatedInt(int min, int max);
void ShowMainMenu();
void HandleCustomerMenu(AllCustomers& customers, AllPurchases& purchases);
void HandlePurchaseMenu(AllCustomers& customers, AllPurchases& purchases);
void HandleFileMenu(AllCustomers& customers, AllPurchases& purchases);
string GetSafeString(const string& prompt, size_t maxLen);

// select a customer by index
int SelectCustomerByIndex(AllCustomers& customers) {
    customers.PrintAll();

    if (customers.GetCount() == 0) {
        cout << "No customers available.\n";
        return -1;
    }

    cout << "Select a customer by number (1 - " << customers.GetCount() << "): ";
    int idx = GetValidatedInt(1, customers.GetCount());
    return idx - 1;
}

// choose a service
Purchase GetServiceOnly(const string& accountNumber) {

    Purchase p;
    p.accountNumber = accountNumber;

    cout << "\nSelect a service type:\n";
    cout << "1. Remote Session - $45\n";
    cout << "2. Onsite Visit - $85\n";
    cout << "3. Malware Cleanup - $120\n";
    cout << "4. SSD Upgrade - $100\n";
    cout << "5. New PC Setup - $150\n";
    cout << "6. Custom Item (manual entry)\n";
    cout << "Enter choice: ";

    int choice = GetValidatedInt(1, 6);
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice) {
    case 1: p.item = "Remote Session";     p.amount = 45.00; break;
    case 2: p.item = "Onsite Visit";       p.amount = 85.00; break;
    case 3: p.item = "Malware Cleanup";    p.amount = 120.00; break;
    case 4: p.item = "SSD Upgrade";        p.amount = 100.00; break;
    case 5: p.item = "New PC Setup";       p.amount = 150.00; break;

    case 6:
        cout << "Enter custom item description: ";
        getline(cin, p.item);

        cout << "Enter amount: $";
        cin >> p.amount;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        break;
    }

    return p;
}

// validated date entry
string GetValidatedDate() {

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string date;

    while (true) {
        cout << "Enter date (MM/DD/YYYY): ";
        getline(cin, date);

        if (date.length() == 10 && date[2] == '/' && date[5] == '/')
            return date;

        cout << "Invalid date format.\n";
    }
}

// recursive purchase entry
void AddPurchasesRecursive(AllCustomers& customers, AllPurchases& purchases) {

    cout << "\nSelect a customer to add purchases.\n";

    int idx = SelectCustomerByIndex(customers);
    if (idx == -1) return;

    const Customer& c = customers.GetCustomerAt(idx);

    cout << "\nAdding purchase(s) for:\n";
    cout << c.firstName << " " << c.lastName << " (Acct: " << c.accountNumber << ")\n\n";

    string date = GetValidatedDate();

    vector<Purchase> sessionList;

    int again = 0;

    do {
        Purchase p = GetServiceOnly(c.accountNumber);
        p.date = date;

        purchases.AddPurchase(p);
        sessionList.push_back(p);

        cout << "\nAdd another service for THIS customer & date? (1 = yes, 0 = no): ";
        again = GetValidatedInt(0, 1);

    } while (again == 1);

    cout << "\nService Summary\n";
    cout << "----------------------------------------\n";

    double total = 0;

    for (const auto& p : sessionList) {
        cout << left << setw(30) << p.item
            << "$" << fixed << setprecision(2) << p.amount << "\n";
        total += p.amount;
    }

    cout << "----------------------------------------\n";
    cout << "TOTAL: $" << fixed << setprecision(2) << total << "\n\n";

    cout << "Add purchases for ANOTHER customer? (1 = yes, 0 = no): ";
    int more = GetValidatedInt(0, 1);

    if (more == 1)
        AddPurchasesRecursive(customers, purchases);
}

// main
int main() {

    AllCustomers customers;
    AllPurchases purchases;

    customers.LoadFromFile("customers.csv");
    purchases.LoadFromFile("purchases.csv");

    int choice = -1;

    cout << "CyberCare Freelance Client Manager\n";
    cout << "Track customers, sessions, and costs.\n";

    do {
        ShowMainMenu();
        cout << "Enter selection (number only): ";
        choice = GetValidatedInt(0, 3);

        switch (choice) {
        case 1: HandleCustomerMenu(customers, purchases); break;
        case 2: HandlePurchaseMenu(customers, purchases); break;
        case 3: HandleFileMenu(customers, purchases); break;
        case 0:
            cout << "auto-save any unsaved work before exit.\n";
            cout << "Goodbye.\n";
            break;
        }

    } while (choice != 0);

    return 0;
}

// validated integer entry
int GetValidatedInt(int min, int max) {
    int value;

    while (true) {
        if (cin >> value) {
            if (value >= min && value <= max)
                return value;

            cout << "Enter a number between " << min << " and " << max << ": ";
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Numbers only: ";
        }
    }
}

// safe string input
string GetSafeString(const string& prompt, size_t maxLen) {

    cout << prompt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string input;
    getline(cin, input);

    if (input.length() > maxLen)
        input = input.substr(0, maxLen);

    return input;
}

// main menu
void ShowMainMenu() {

    cout << "\nMain Menu\n";
    cout << "1. Customer Management\n";
    cout << "2. Purchase / Session Management\n";
    cout << "3. File / Save Options\n";
    cout << "0. Exit\n";
}

// CUSTOMER MANAGEMENT MENU
void HandleCustomerMenu(AllCustomers& customers, AllPurchases& purchases) {

    int choice = -1;

    do {
        cout << "\nCustomer Management\n";
        cout << "1. View / Search Customers\n";
        cout << "2. Edit Customers\n";
        cout << "3. Add new customer(s)\n";
        cout << "0. Back to Main Menu\n";
        cout << "\nEnter choice: ";

        choice = GetValidatedInt(0, 3);

        switch (choice) {

        case 1: {
            int vchoice = -1;

            do {
                cout << "\nView / Search Customers\n";
                cout << "1. Print all customers\n";
                cout << "2. Sort customers\n";
                cout << "3. View customer details + purchases\n";
                cout << "4. Print total spend for a customer\n";
                cout << "0. Back\n";
                cout << "\nEnter choice: ";

                vchoice = GetValidatedInt(0, 4);

                switch (vchoice) {

                case 1:
                {
                    cout << "\n--- Customer List ---\n\n";
                    customers.PrintAll();
                    cout << "\nPress ENTER to return...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                    break;
                }

                case 2:
                {
                    cout << "\nSort Customers\n";
                    cout << "1. By Name (A to Z)\n";
                    cout << "2. By Name (Z to A)\n";
                    cout << "3. By Business (A to Z)\n";
                    cout << "4. By Business (Z to A)\n";
                    cout << "\nEnter choice: ";

                    int s = GetValidatedInt(1, 4);

                    if (s == 1) customers.SortByName(true);
                    if (s == 2) customers.SortByName(false);
                    if (s == 3) customers.SortByBusiness(true);
                    if (s == 4) customers.SortByBusiness(false);

                    customers.PrintAll();
                    break;
                }

                case 3:
                {
                    int idx = SelectCustomerByIndex(customers);
                    if (idx == -1) break;

                    const Customer& c = customers.GetCustomerAt(idx);

                    cout << "\nCustomer Details\n";
                    cout << "--------------------------------------------------\n";
                    cout << "Name:      " << c.firstName << " " << c.lastName << "\n";
                    cout << "Business:  " << c.businessName << "\n";
                    cout << "Account #: " << c.accountNumber << "\n\n";
                    cout << "Address:\n";
                    cout << "    Street: " << c.streetAddress << "\n";
                    cout << "    City:   " << c.city << "\n";
                    cout << "    State:  " << c.state << "\n";
                    cout << "    Zip:    " << c.zipCode << "\n\n";
                    cout << "Phone:     " << c.phoneNumber << "\n";
                    cout << "Email:     " << c.email << "\n\n";

                    auto list = purchases.GetPurchasesForAccount(c.accountNumber);

                    cout << "Purchases:\n";
                    cout << "--------------------------------------------------\n";

                    if (list.empty())
                        cout << "No purchases found.\n";
                    else {
                        for (const auto& p : list) {
                            cout << left << setw(12) << p.date
                                << left << setw(25) << p.item
                                << " $" << fixed << setprecision(2) << p.amount << "\n";
                        }
                    }

                    break;
                }

                case 4:
                {
                    int idx2 = SelectCustomerByIndex(customers);
                    if (idx2 == -1) break;

                    const Customer& c2 = customers.GetCustomerAt(idx2);

                    double total = purchases.GetTotalForAccount(c2.accountNumber);
                    cout << "\nTotal spend: $" << fixed << setprecision(2) << total << "\n";
                    break;
                }

                } // end inner switch

            } while (vchoice != 0);

            break;
        }

        case 2:
        {
            int echoice = -1;

            do {
                cout << "\nEdit Customers\n";
                cout << "1. Update customer information\n";
                cout << "2. Delete customer\n";
                cout << "0. Back\n";
                cout << "\nEnter choice: ";

                echoice = GetValidatedInt(0, 2);

                switch (echoice) {

                case 1:
                {
                    int idx = SelectCustomerByIndex(customers);
                    if (idx == -1) break;

                    customers.UpdateCustomerInteractive(idx);
                    break;
                }

                case 2:
                {
                    int idx = SelectCustomerByIndex(customers);
                    if (idx == -1) break;

                    cout << "\nDelete this customer? (1 = yes, 0 = no): ";
                    int confirm = GetValidatedInt(0, 1);

                    if (confirm == 1)
                        customers.DeleteCustomer(idx);
                    else
                        cout << "Deletion cancelled.\n";

                    break;
                }

                case 0:
                    break;

                } // end echoice switch

            } while (echoice != 0);

            break;
        }

        case 3:
            customers.AddCustomersRecursive();
            break;

        case 0:
            break;

        } // end choice switch

    } while (choice != 0);
}

// PURCHASE MANAGEMENT MENU
void HandlePurchaseMenu(AllCustomers& customers, AllPurchases& purchases) {

    int choice = -1;

    do {
        cout << "\nPurchase / Session Management\n";
        cout << "1. Add a new purchase / session for a customer\n";
        cout << "2. Add multiple purchases / sessions (recursive)\n";
        cout << "3. View all purchases / sessions for a customer\n";
        cout << "0. Back to Main Menu\n";
        cout << "\nEnter choice: ";

        choice = GetValidatedInt(0, 3);

        switch (choice) {

        case 1:
        {
            int idx = SelectCustomerByIndex(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);
            string date = GetValidatedDate();

            vector<Purchase> sessionList;

            int again = 0;

            do {
                Purchase p = GetServiceOnly(c.accountNumber);
                p.date = date;

                purchases.AddPurchase(p);
                sessionList.push_back(p);

                cout << "Add another service? (1 = yes, 0 = no): ";
                again = GetValidatedInt(0, 1);

            } while (again == 1);

            cout << "\nService Summary\n";
            cout << "--------------------------------------------\n";

            double total = 0;

            for (const auto& p : sessionList) {
                cout << left << setw(15) << p.date
                    << left << setw(25) << p.item
                    << "$" << fixed << setprecision(2) << p.amount << "\n";
                total += p.amount;
            }

            cout << "--------------------------------------------\n";
            cout << "TOTAL: $" << total << "\n";
            break;
        }

        case 2:
            AddPurchasesRecursive(customers, purchases);
            break;

        case 3:
        {
            int idx = SelectCustomerByIndex(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            auto list = purchases.GetPurchasesForAccount(c.accountNumber);

            cout << "\nPurchase History for "
                << c.firstName << " " << c.lastName
                << " (Acct: " << c.accountNumber << ")\n";

            cout << "--------------------------------------------\n";

            if (list.empty()) {
                cout << "No purchases found.\n";
                break;
            }

            for (const auto& p : list) {
                cout << left << setw(15) << p.date
                    << left << setw(25) << p.item
                    << "$" << fixed << setprecision(2) << p.amount
                    << "\n";
            }

            cout << "--------------------------------------------\n";
            break;
        }

        case 0:
            break;

        } // end switch

    } while (choice != 0);
}

// FILE MENU
void HandleFileMenu(AllCustomers& customers, AllPurchases& purchases) {

    int choice = -1;

    do {
        cout << "\nFile / Save Options\n";
        cout << "1. Save changes (overwrite original files)\n";
        cout << "2. Save changes as new files\n";
        cout << "0. Back to Main Menu\n";
        cout << "\nEnter choice: ";

        choice = GetValidatedInt(0, 2);

        switch (choice) {

        case 1:
            customers.SaveToFile("customers.csv");
            purchases.SaveToFile("purchases.csv");
            break;

        case 2:
        {
            string cust = GetSafeString("Enter new customer filename: ", 80);
            string pur = GetSafeString("Enter new purchases filename: ", 80);

            customers.SaveToFile(cust);
            purchases.SaveToFile(pur);
            break;
        }

        case 0:
            break;

        } // end switch

    } while (choice != 0);
}
