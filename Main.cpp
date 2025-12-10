#include <iostream>
#include <string>
#include <limits>
#include "AllCustomers.h"
#include "AllPurchases.h"

using namespace std;

// prototypes
int  GetValidatedInt(int min, int max);
void ShowMainMenu();
void HandleCustomerMenu(AllCustomers& customers, AllPurchases& purchases);
void HandlePurchaseMenu(AllCustomers& customers, AllPurchases& purchases);
void HandleFileMenu(AllCustomers& customers, AllPurchases& purchases);
//got help from chatgpt for this workflow function
void CreateWorkflow(AllCustomers& customers, AllPurchases& purchases);
string GetSafeString(const string& prompt, size_t maxLen);
//this will print out a numbered list of all the clients and will force
//the user to pick a valid input
int SelectCustomerMenu(const AllCustomers& customers) {
    int count = customers.GetCount();
    if (count == 0) {
        cout << "No customers available.\n";
        return -1;
    }

    cout << "\nSelect a Customer:\n";
    for (int i = 0; i < count; i++) {
        const Customer& c = customers.GetCustomerAt(i);
        cout << i + 1 << ". "
            << c.firstName << " " << c.lastName
            << "  (Acct: " << c.accountNumber << ")\n";
    }

    cout << "Enter choice (1-" << count << "): ";
    int choice = GetValidatedInt(1, count);

    return choice - 1;
}


int main() {
    AllCustomers customers;
    AllPurchases purchases;
    int choice = -1;

    cout << "CyberCare Freelance Client Manager\n";
    cout << "Track customers, sessions, and costs.\n";

    do {
        ShowMainMenu();
        cout << "Enter selection (number only): ";
        choice = GetValidatedInt(0, 4);

        switch (choice) {
        case 1:
            HandleCustomerMenu(customers, purchases);
            break;
        case 2:
            HandlePurchaseMenu(customers, purchases);
            break;
        case 3:
            CreateWorkflow(customers, purchases);
            break;
        case 4:
            HandleFileMenu(customers, purchases);
            break;
        case 0:
            cout << "auto-save any unsaved work before exit.\n";
            cout << "Goodbye.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}
//forces user to enter a valid integer within a range
int GetValidatedInt(int min, int max) {
    int value;

    while (true) {
        if (cin >> value) {
            if (value >= min && value <= max) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            else {
                cout << "Enter a number between "
                    << min << " and " << max << ": ";
            }
        }
        else {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Numbers only: ";
        }
    }
}
//prompts and clears left over input junk
string GetSafeString(const string& prompt, size_t maxLen) {
    cout << prompt;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    string input;
    getline(cin, input);

    if (input.length() > maxLen) {
        input = input.substr(0, maxLen);
    }
    return input;
}
//main menu display
void ShowMainMenu() {
    cout << "\nMain Menu\n";
    cout << "1. Customer Management\n";
    cout << "2. Purchase / Session Management\n";
    cout << "3. Create Service Estimate / Checklist\n";
    cout << "4. File / Save Options\n";
    cout << "0. Exit\n";
}

void HandleCustomerMenu(AllCustomers& customers, AllPurchases& purchases) {
    int choice = -1;

    do {
        cout << "\nCustomer Management\n";
        cout << "1. Print all customers\n";
        cout << "2. Sort customers \n";
        cout << "3. View a customer's details + purchases\n";
        cout << "4. Print total spend for a customer\n";
        cout << "5. Add new customer(s)\n";
        cout << "6. Update a customer's information\n";
        cout << "7. Delete a customer\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";

        choice = GetValidatedInt(0, 7);

        switch (choice) {
        case 1:
            customers.PrintAll();
            break;

        case 2: {
            cout << "\nSort Customers\n";
            cout << "1. Ascending (A ? Z)\n";
            cout << "2. Descending (Z ? A)\n";
            cout << "Enter choice: ";

            int sortChoice = GetValidatedInt(1, 2);

            bool ascending = (sortChoice == 1);
            customers.SortByName(ascending);

            customers.PrintAll();
            break;
        }

        case 3: {
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);
            cout << "\nSelected Customer:\n";
            cout << c.firstName << " " << c.lastName
                << "  Acct:" << c.accountNumber << "\n";

            auto list = purchases.GetPurchasesForAccount(c.accountNumber);
            cout << "Purchases:\n";
            for (const auto& p : list)
                cout << "- " << p.date << "  " << p.item
                << "  $" << p.amount << "\n";

            break;
        }

        case 4: {
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const auto& c = customers.GetCustomerAt(idx);
            double total = purchases.GetTotalForAccount(c.accountNumber);

            cout << "Total spend: $" << total << "\n";

            break;
        }

        case 5:
            customers.AddCustomersRecursive();
            break;

        case 6:
            cout << "select customer and update info.\n";
            break;

        case 7:
            cout << "select customer and delete.\n";
            break;

        case 0:
            cout << "Returning to main menu.\n";
            break;
        }
    } while (choice != 0);
}

void HandlePurchaseMenu(AllCustomers& customers, AllPurchases& purchases) {
    int choice = -1;

    do {
        cout << "\nPurchase / Session Management\n";
        cout << "1. Add a new purchase / session for a customer\n";
        cout << "2. Add multiple purchases / sessions (recursive)\n";
        cout << "3. View all purchases / sessions for a customer\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";

        choice = GetValidatedInt(0, 3);

        switch (choice) {
        case 1:
            cout << "select customer by account, then add new purchase.\n";
            break;
        case 2:
            cout << "recursive add purchases.\n";
            break;
        case 3:
            cout << "select customer and list purchases.\n";
            break;
        case 0:
            cout << "Returning to main menu.\n";
            break;
        }
    } while (choice != 0);
}

void HandleFileMenu(AllCustomers& customers, AllPurchases& purchases) {
    int choice = -1;

    do {
        cout << "\nFile / Save Options\n";
        cout << "1. Save changes (overwrite original files)\n";
        cout << "2. Save changes as new files\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter choice: ";

        choice = GetValidatedInt(0, 2);

        switch (choice) {
        case 1:
            customers.SaveToFile("customers.csv");
            purchases.SaveToFile("purchases.csv");
            break;

        case 2: {
            cout << "Enter new customer filename: ";
            string cust = GetSafeString("", 80);

            cout << "Enter new purchases filename: ";
            string pur = GetSafeString("", 80);

            customers.SaveToFile(cust);
            purchases.SaveToFile(pur);
            break;
        }

        case 0:
            cout << "Returning to main menu.\n";
            break;
        }
    } while (choice != 0);
}

void CreateWorkflow(AllCustomers& customers, AllPurchases& purchases) {
    cout << "\nService Estimate / Checklist\n";
    cout << "- Ask: new or existing client.\n";
    cout << "- If existing: show indexed list and select.\n";
    cout << "- If new: create customer first.\n";
    cout << "- Ask for complaint / issue text.\n";
    cout << "- Let user add service items (remote, onsite, parts, SSD sizes).\n";
    cout << "- Compute estimated total and optionally log as purchases.\n";
}
