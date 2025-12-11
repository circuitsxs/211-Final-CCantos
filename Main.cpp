#include <iostream>
#include <string>
#include <limits>
#include <iomanip> //added for cosmetic edits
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
int SelectCustomerMenu(AllCustomers& customers) {
    customers.PrintAll();

    cout << "\nEnter Account Number: ";
    string acct;
    cin >> acct;

    int idx = customers.FindByAccount(acct);
    if (idx == -1) {
        cout << "Account not found.\n";
        return -1;
    }

    return idx;
}
Purchase GetPurchaseInput(const string& accountNumber) {
    Purchase p;
    p.accountNumber = accountNumber;

    cout << "Enter item / session description: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, p.item);

    cout << "Enter date (MM/DD/YYYY): ";
    getline(cin, p.date);

    cout << "Enter amount: $";
    cin >> p.amount;

    return p;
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
        case 1: {
            cout << "Select a customer to add a purchase.\n";
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nAdding a new purchase for:\n";
            cout << c.firstName << " " << c.lastName
                << " (Acct: " << c.accountNumber << ")\n\n";

            Purchase p = GetPurchaseInput(c.accountNumber);
            purchases.AddPurchase(p);

            cout << "\nPurchase added successfully.\n\n";
            break;
        }

		case 2: { // updated sorting options
            cout << "\nSort Customers\n";
            cout << "1. By Name (A to Z)\n";
            cout << "2. By Name (Z to A)\n";
            cout << "3. By Business (A to Z)\n";
            cout << "4. By Business (Z to A)\n";
            cout << "\nEnter choice:\n ";

            int sortChoice = GetValidatedInt(1, 4);

            switch (sortChoice) {
            case 1:
                customers.SortByName(true);
                break;
            case 2:
                customers.SortByName(false);
                break;
            case 3:
                customers.SortByBusiness(true);
                break;
            case 4:
                customers.SortByBusiness(false);
                break;
            }

            customers.PrintAll();
            break;
        }
			  //serious cosmetic update to customer details view
        case 3: {
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nCustomer Details\n";
            cout << "--------------------------------------------------\n";

            cout << "Name:           " << c.firstName << " " << c.lastName << "\n";
            cout << "Business:       " << c.businessName << "\n";
            cout << "Account #:      " << c.accountNumber << "\n\n";

            cout << "Address:\n";
            cout << "    Street:     " << c.streetAddress << "\n";
            cout << "    City:       " << c.city << "\n";
            cout << "    State:      " << c.state << "\n";
            cout << "    Zip:        " << c.zipCode << "\n\n";
            cout << "Phone:          " << c.phoneNumber << "\n";
            cout << "Email:          " << c.email << "\n\n";

            // Purchases section
            auto list = purchases.GetPurchasesForAccount(c.accountNumber);

            cout << "Purchases:\n";
            cout << "--------------------------------------------------\n";

            if (list.empty()) {
                cout << "No purchases found for this customer.\n";
            }
            else {
                for (const auto& p : list) {
                    cout << p.date << "    "
                        << left << setw(25) << p.item
                        << " $" << fixed << setprecision(2) << p.amount << "\n";
                }
            }

            cout << "\n";
            break;
        }

        case 4: {
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const auto& c = customers.GetCustomerAt(idx);
            double total = purchases.GetTotalForAccount(c.accountNumber);

            cout << "\nTotal spend: $" << total << "\n";

            break;
        }

        case 5:
            customers.AddCustomersRecursive();
            break;
			//updated customer info interactive edit
        case 6: {
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;  // no customers

            // Display the current customer before editing
            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nEditing Customer:\n";
            cout << c.firstName << " " << c.lastName
                << " (Acct: " << c.accountNumber << ")\n\n";

            customers.UpdateCustomerInteractive(idx);

            break;
        }

		case 7: {  //serious case 7 update for delete confirmation
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nYou are about to delete this customer:\n";
            cout << "--------------------------------------------\n";
            cout << "Name:      " << c.firstName << " " << c.lastName << "\n";
            cout << "Business:  " << c.businessName << "\n";
            cout << "Account #: " << c.accountNumber << "\n";
            cout << "City:      " << c.city << "\n";
            cout << "State:     " << c.state << "\n";
            cout << "Zip:       " << c.zipCode << "\n";
            cout << "Phone:     " << c.phoneNumber << "\n";
            cout << "Email:     " << c.email << "\n";
            cout << "--------------------------------------------\n";

            cout << "\nAre you sure you want to delete this customer? (1 = Yes, 0 = No): ";
            int confirm;
            cin >> confirm;

            if (confirm == 1) {
                customers.DeleteCustomer(idx);
                cout << "\nCustomer deleted successfully.\n";
            }
            else {
                cout << "\nCustomer NOT deleted.\n";
            }

            break;
        }
        case 0:
            cout << "Returning to main menu.\n";
            break;
        }
    } while (choice != 0);
}
//major update to purchase menu for better flow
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

            //ADD ONE PURCHASE
            case 1: {
            cout << "Select a customer to add a purchase.\n";
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nAdding new purchase for:\n";
            cout << c.firstName << " " << c.lastName
                << " (Acct: " << c.accountNumber << ")\n\n";

            Purchase p = GetPurchaseInput(c.accountNumber);
            purchases.AddPurchase(p);

            cout << "\nPurchase added successfully.\n\n";
            break;
        }

              //ADD MULTIPLE PURCHASES
            case 2: {
            cout << "Select a customer to add multiple purchases.\n";
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nAdding purchases for:\n";
            cout << c.firstName << " " << c.lastName
                << " (Acct: " << c.accountNumber << ")\n\n";

            int again = 0;

            do {
                Purchase p = GetPurchaseInput(c.accountNumber);
                purchases.AddPurchase(p);

                cout << "\nAdd another? (1 = yes, 0 = no): ";
                cin >> again;

            } while (again == 1);

            cout << "\nAll purchases added.\n\n";
            break;
        }

              //VIEW PURCHASE HISTORY
             
        case 3: {
            cout << "Select a customer to view purchases.\n";
            int idx = SelectCustomerMenu(customers);
            if (idx == -1) break;

            const Customer& c = customers.GetCustomerAt(idx);

            cout << "\nPurchase History for:\n";
            cout << c.firstName << " " << c.lastName
                << " (Acct: " << c.accountNumber << ")\n";
            cout << "--------------------------------------------------\n";

            auto list = purchases.GetPurchasesForAccount(c.accountNumber);

            if (list.empty()) {
                cout << "No purchases found for this customer.\n\n";
                break;
            }

            for (const auto& p : list) {
                cout << left << setw(12) << p.date
                    << left << setw(30) << p.item
                    << "$" << fixed << setprecision(2) << p.amount
                    << "\n";
            }

            cout << "\n";
            break;
        }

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
