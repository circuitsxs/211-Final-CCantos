#include "AllPurchases.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits>
#include <algorithm>
using namespace std;

// trim helper (kept discreet)
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

// safe substring cut (silent, no prompts)
static string Limit(const string& s, size_t maxLen) {
    if (s.length() <= maxLen) return s;
    return s.substr(0, maxLen);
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

        // ORDER MUST MATCH SAVE FORMAT
        getline(ss, p.accountNumber, ',');
        p.accountNumber = Trim(p.accountNumber);

        getline(ss, p.date, ',');
        p.date = Limit(Trim(p.date), 12); // MM/DD/YYYY fits in 10–12 chars

        getline(ss, p.item, ',');
        p.item = Limit(Trim(p.item), 60);   // prevent overflow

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
        finalName += ".csv"; // discreet .csv append

    ofstream outFile(finalName);
    if (!outFile.is_open()) {
        cout << "Error saving purchases.\n";
        return false;
    }

    // ORDER MUST MATCH LOAD FORMAT
    for (const auto& p : purchases) {
        outFile << p.accountNumber << ","
            << Limit(p.date, 12) << ","
            << Limit(p.item, 60) << ","
            << p.amount << "\n";
    }

    outFile.close();
    cout << "Purchases Saved to: " << finalName << "\n";
    return true;
}

// add a purchase to the vector
void AllPurchases::AddPurchase(const Purchase& p) {
    purchases.push_back(p);
}

// get all purchases for one account
vector<Purchase> AllPurchases::GetPurchasesForAccount(const string& accountNumber) const {

    vector<Purchase> list;
    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber)
            list.push_back(p);
    }
    return list;
}

// compute total spent by one customer
double AllPurchases::GetTotalForAccount(const string& accountNumber) const {

    double total = 0.0;
    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber)
            total += p.amount;
    }
    return total;
}
