#include <iostream>
#include <string>
#include <limits>

using namespace std;


// prototypes
int  GetValidatedInt();
void ShowMainMenu();
void HandleCustomerMenu();
void HandlePurchaseMenu();
void HandleFileMenu();
void CreateServiceEstimateWorkflow();

int main() {
	// figuring out github solo project setup
    // need to load customers and purchases from files in constructors
    // loook up later how to call customers.LoadFromFile("customers.txt"); etc.

    int choice = -1;

    cout << "CyberCare Freelance Client Manager\n";
    cout << "Track customers, sessions, and costs.\n";

    do {
        ShowMainMenu();
        cout << "Enter selection (number only): ";
        choice = GetValidatedInt(0, 4);
        // add my safeguards to prevent code from breaking

        switch (choice) {
        case 1:
            HandleCustomerMenu(customers, purchases);
            break;
        case 2:
            HandlePurchaseMenu(customers, purchases);
            break;
        case 3:
            CreateServiceEstimateWorkflow(customers, purchases);
            break;
        case 4:
            HandleFileMenu(customers, purchases);
            break;
        case 0:
            cout << "To-Do: auto-save any unsaved work before exit.\n";
            cout << "Goodbye.\n";
            break;
        }
    } while (choice != 0);

    return 0;
}



