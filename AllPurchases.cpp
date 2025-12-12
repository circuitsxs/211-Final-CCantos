#include "AllPurchases.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
using namespace std;

// not a part of the class but local utility
// trim helper
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

// load all purchases from CSV
bool AllPurchases::LoadFromFile(const string& filename) {

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Purchases file not found.\n";
        return false;
    }

    purchases.clear();
    string line;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Purchase p;

        // must match save format
        getline(ss, p.accountNumber, ','); p.accountNumber = Trim(p.accountNumber);
        getline(ss, p.date, ',');          p.date = Trim(p.date);
        getline(ss, p.item, ',');          p.item = Trim(p.item);

        string amountStr;
        getline(ss, amountStr, ',');
        amountStr = Trim(amountStr);

        try {
            p.amount = stod(amountStr);
        }
        catch (...) {
            p.amount = 0.0;
        }

        purchases.push_back(p);
    }

    file.close();
    return true;
}

// save purchases to CSV
bool AllPurchases::SaveToFile(const string& filename) const {

    string finalName = filename;
    if (finalName.find('.') == string::npos)
        finalName += ".csv";

    ofstream outFile(finalName);
    if (!outFile.is_open()) {
        cout << "Error saving purchases.\n";
        return false;
    }

    // must match load format
    for (const auto& p : purchases) {
        outFile << p.accountNumber << ","
            << p.date << ","
            << p.item << ","
            << p.amount << "\n";
    }

    outFile.close();
    return true;
}

// add a purchase
void AllPurchases::AddPurchase(const Purchase& p) {
    purchases.push_back(p);
}

// get purchases for one account
vector<Purchase> AllPurchases::GetPurchasesForAccount(const string& accountNumber) const {

    vector<Purchase> list;

    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber)
            list.push_back(p);
    }

    return list;
}

// compute total for one account
double AllPurchases::GetTotalForAccount(const string& accountNumber) const {

    double total = 0.0;

    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber)
            total += p.amount;
    }

    return total;
}
