#include <iostream>
#include <string>
#include <limits>
#include <iomanip>
#include <sstream>
#include <vector>
#include <fstream>
#define NOMINMAX

#ifdef _WIN32
#include <windows.h>
#endif

#include "AllCustomers.h"
#include "AllPurchases.h"

using namespace std;

// color helper
#ifdef _WIN32
void SetColor(WORD color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
const WORD VW_PINK = FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD VW_CYAN = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
const WORD VW_PURPLE = FOREGROUND_RED | FOREGROUND_BLUE;
const WORD VW_WHITE = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
#else
void SetColor(int) {}
const int VW_PINK = 0, VW_CYAN = 0, VW_PURPLE = 0, VW_WHITE = 0;
#endif

void VaporHeader(const string& title) {
    SetColor(VW_CYAN);
    cout << "\n" << title << "\n";
    SetColor(VW_WHITE);
}

// pause helper
void WaitForEnter() {
    cout << "\nPress ENTER to return...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

// validated integer input
int GetValidatedInt(int min, int max) {
    string input;
    int value;

    while (true) {
        cout << "> ";
        getline(cin, input);
        stringstream ss(input);

        if (ss >> value && value >= min && value <= max)
            return value;

        cout << "Enter a number between " << min << " and " << max << ".\n";
    }
}

// safe string input
string GetSafeString(const string& prompt, size_t maxLen) {
    cout << prompt;
    string input;
    getline(cin, input);
    if (input.length() > maxLen)
        input = input.substr(0, maxLen);
    return input;
}

// select customer index
int SelectCustomerByIndex(AllCustomers& customers) {
    customers.PrintAll();

    if (customers.GetCount() == 0)
        return -1;

    cout << "\nSelect a customer (1 - " << customers.GetCount() << ")\n";
    return GetValidatedInt(1, customers.GetCount()) - 1;
}

// select service
Purchase GetServiceOnly(const string& accountNumber) {
    Purchase p;
    p.accountNumber = accountNumber;

    cout << "\nSelect a service\n";
    cout << "1. Remote Session          $45\n";
    cout << "2. Onsite Visit            $85\n";
    cout << "3. Malware Cleanup        $120\n";
    cout << "4. SSD Upgrade            $100\n";
    cout << "5. New PC Setup           $150\n";
    cout << "6. Custom Service\n";

    int choice = GetValidatedInt(1, 6);

    switch (choice) {
    case 1: p.item = "Remote Session";  p.amount = 45;  break;
    case 2: p.item = "Onsite Visit";    p.amount = 85;  break;
    case 3: p.item = "Malware Cleanup"; p.amount = 120; break;
    case 4: p.item = "SSD Upgrade";     p.amount = 100; break;
    case 5: p.item = "New PC Setup";    p.amount = 150; break;
    case 6: {
        string amt;
        cout << "Service description: ";
        getline(cin, p.item);
        cout << "Amount: ";
        getline(cin, amt);

        if (!amt.empty() && amt[0] == '$')
            amt.erase(0, 1);

        try { p.amount = stod(amt); }
        catch (...) { p.amount = 0.0; }
        break;
    }
    }
    return p;
}

// date input
string GetValidatedDate() {
    string date;
    cout << "Enter date (MM/DD/YYYY): ";
    getline(cin, date);
    return date;
}

// recursive purchase entry
void AddPurchasesRecursive(AllCustomers& customers, AllPurchases& purchases) {
    int idx = SelectCustomerByIndex(customers);
    if (idx == -1) return;

    const Customer& c = customers.GetCustomerAt(idx);
    string date = GetValidatedDate();
    vector<Purchase> list;

    int again;
    do {
        Purchase p = GetServiceOnly(c.accountNumber);
        p.date = date;
        purchases.AddPurchase(p);
        list.push_back(p);

        cout << "\nAdd another? (1 yes, 0 no)\n";
        again = GetValidatedInt(0, 1);
    } while (again == 1);

    double total = 0;
    cout << "\nService Summary\n";

    for (const auto& p : list) {
        cout << left << setw(32) << p.item
            << "$" << fixed << setprecision(2) << p.amount << "\n";
        total += p.amount;
    }

    cout << "TOTAL: $" << fixed << setprecision(2) << total << "\n";

    cout << "\nAnother customer? (1 yes, 0 no)\n";
    if (GetValidatedInt(0, 1) == 1)
        AddPurchasesRecursive(customers, purchases);
}

// main menu
void ShowMainMenu() {
    SetColor(VW_PINK);
    cout << "\n      CyberCare Freelance Client Manager\n";
    SetColor(VW_PURPLE);
    cout << "      Track customers, sessions, and costs\n\n";

    SetColor(VW_CYAN);
    cout << "   1. Customer Management\n";
    cout << "   2. Purchase / Session Management\n";
    cout << "   3. File / Save Options\n";
    cout << "   0. Exit\n";

    SetColor(VW_WHITE);
}

// customer menu
// customer menu
void HandleCustomerMenu(AllCustomers& customers, AllPurchases&) {
    int choice;
    do {
        VaporHeader("Customer Management");

        cout << "1. View Customers\n";
        cout << "2. Edit Customer\n";
        cout << "3. Add New Customer\n";
        cout << "0. Back\n";

        choice = GetValidatedInt(0, 3);

        if (choice == 1) {
            customers.PrintAll();

            cout << "\nSort customers?\n";
            cout << "1. Last name (A-Z)\n";
            cout << "2. Last name (Z-A)\n";
            cout << "3. Business name (A-Z)\n";
            cout << "4. Business name (Z-A)\n";
            cout << "0. No sorting\n";

            int sortChoice = GetValidatedInt(0, 4);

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
            default:
                break;
            }

            if (sortChoice != 0) {
                cout << "\nSorted Results:\n";
                customers.PrintAll();
            }

            WaitForEnter();
        }
        else if (choice == 2) {
            int idx = SelectCustomerByIndex(customers);
            if (idx != -1)
                customers.UpdateCustomerInteractive(idx);
        }
        else if (choice == 3) {
            customers.AddCustomersRecursive();
        }

    } while (choice != 0);
}



// purchase menu
void HandlePurchaseMenu(AllCustomers& customers, AllPurchases& purchases) {
    int choice;
    do {
        VaporHeader("Purchase / Session Management");

        cout << "1. Add Purchase\n";
        cout << "2. Add Multiple Purchases\n";
        cout << "3. View Purchase History\n";
        cout << "0. Back\n";

        choice = GetValidatedInt(0, 3);

        if (choice == 1) {
            int idx = SelectCustomerByIndex(customers);
            if (idx != -1) {
                const Customer& c = customers.GetCustomerAt(idx);
                Purchase p = GetServiceOnly(c.accountNumber);
                p.date = GetValidatedDate();
                purchases.AddPurchase(p);
                WaitForEnter();
            }
        }
        else if (choice == 2) {
            AddPurchasesRecursive(customers, purchases);
        }
        else if (choice == 3) {
            int idx = SelectCustomerByIndex(customers);
            if (idx != -1) {
                const Customer& c = customers.GetCustomerAt(idx);
                auto list = purchases.GetPurchasesForAccount(c.accountNumber);

                double total = 0;
                cout << "\nPurchase History\n";

                cout << left
                    << setw(12) << "Date"
                    << setw(45) << "Service"
                    << right << setw(10) << "Amount"
                    << "\n";

                cout << string(70, '-') << "\n";

                for (const auto& p : list) {
                    cout << left
                        << setw(12) << p.date
                        << setw(45) << p.item
                        << right << setw(10) << fixed << setprecision(2) << p.amount
                        << "\n";
                    total += p.amount;
                }

                cout << string(70, '-') << "\n";
                cout << left << setw(57) << "TOTAL SPENT:"
                    << right << setw(10) << fixed << setprecision(2) << total << "\n";

                WaitForEnter();

            }
        }

    } while (choice != 0);
}

// file menu
void HandleFileMenu(AllCustomers& customers, AllPurchases& purchases) {
    int choice;
    do {
        VaporHeader("File / Save Options");

        cout << "1. Save original files\n";
        cout << "2. Save as new files\n";
        cout << "3. Generate references & skillset\n";
        cout << "0. Back\n";

        choice = GetValidatedInt(0, 3);

        if (choice == 1) {
            customers.SaveToFile("customers.csv");
            purchases.SaveToFile("purchases.csv");
            WaitForEnter();
        }
        else if (choice == 2) {
            customers.SaveToFile(GetSafeString("Customer file: ", 80));
            purchases.SaveToFile(GetSafeString("Purchase file: ", 80));
            WaitForEnter();
        }
        else if (choice == 3) {
            ofstream out("references_skillset.txt");

            out << "CHARLENE CANTOS\n";
            out << "Computer Technician / Onsite & Remote Support\n\n";

            out << "REFERENCES\n\n";

            for (int i = 0; i < customers.GetCount(); i++) {
                const Customer& c = customers.GetCustomerAt(i);

                out << c.firstName << " " << c.lastName << "\n";

                if (!c.businessName.empty())
                    out << c.businessName << "\n";

                if (!c.phoneNumber.empty())
                    out << "Phone: " << c.phoneNumber << "\n";

                if (!c.email.empty())
                    out << "Email: " << c.email << "\n";

                out << "\n";
            }

            out << "SKILLSET\n\n";

            for (const auto& s : purchases.GetUniqueItems())
                out << "- " << s << "\n";

            out.close();

            cout << "File created: references_skillset.txt\n";
            WaitForEnter();
        }

    } while (choice != 0);
}

// main
int main() {
    AllCustomers customers;
    AllPurchases purchases;

    customers.LoadFromFile("customers.csv");
    purchases.LoadFromFile("purchases.csv");

    int choice;
    do {
        ShowMainMenu();
        choice = GetValidatedInt(0, 3);
        if (choice == 1) HandleCustomerMenu(customers, purchases);
        else if (choice == 2) HandlePurchaseMenu(customers, purchases);
        else if (choice == 3) HandleFileMenu(customers, purchases);
    } while (choice != 0);

    return 0;
}
