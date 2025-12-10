#include "AllPurchases.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

//This will load all purchases from CSV - will need to edit for neatness later
bool AllPurchases::LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "File not Found\n";
        return false;
    }

    purchases.clear();

    string line;
    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Purchase p;

        getline(ss, p.accountNumber, ',');
        getline(ss, p.item, ',');
        getline(ss, p.date, ',');

        string amountStr;
        getline(ss, amountStr, ',');
        p.amount = stod(amountStr);

        purchases.push_back(p);
    }

    cout << "Loaded " << purchases.size() << " purchases.\n";
    return true;
}

//Save all purchases to CSV
bool AllPurchases::SaveToFile(const string& filename) const {
    ofstream file(filename);
    if (!file.is_open()) {
        cout << "Error\n";
        return false;
    }

    for (const auto& p : purchases) {
        file << p.accountNumber << ","
            << p.item << ","
            << p.date << ","
            << p.amount << "\n";
    }

    cout << "Purchases saved to " << filename << "\n";
    return true;
}

//Add a purchase to the vector
void AllPurchases::AddPurchase(const Purchase& p) {
    purchases.push_back(p);
}

//Get all purchases for a specific customer
vector<Purchase> AllPurchases::GetPurchasesForAccount(const string& accountNumber) const {
    vector<Purchase> results;

    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber) {
            results.push_back(p);
        }
    }

    return results;
}

//Compute total spend for a specific customer
double AllPurchases::GetTotalForAccount(const string& accountNumber) const {
    double total = 0.0;

    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber) {
            total += p.amount;
        }
    }

    return total;
}