#include "AllPurchases.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

// trim helper
static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

// load purchases from CSV
bool AllPurchases::LoadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    purchases.clear();
    string line;

    // skip header
    getline(file, line);

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        Purchase p;
        string amountStr;

        getline(ss, p.date, ',');
        getline(ss, p.accountNumber, ',');
        getline(ss, p.item, ',');
        getline(ss, amountStr, ',');

        p.date = Trim(p.date);
        p.accountNumber = Trim(p.accountNumber);
        p.item = Trim(p.item);

        try {
            p.amount = stod(amountStr);
        }
        catch (...) {
            p.amount = 0.0;
        }

        purchases.push_back(p);
    }

    return true;
}

// save purchases to CSV
bool AllPurchases::SaveToFile(const string& filename) const {
    string finalName = filename;
    if (finalName.find('.') == string::npos)
        finalName += ".csv";

    ofstream out(finalName);
    if (!out.is_open()) return false;

    out << "date,accountNumber,item,amount\n";

    for (const auto& p : purchases) {
        out << p.date << ","
            << p.accountNumber << ","
            << p.item << ","
            << p.amount << "\n";
    }

    return true;
}

// add purchase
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

// total for one account
double AllPurchases::GetTotalForAccount(const string& accountNumber) const {
    double total = 0.0;
    for (const auto& p : purchases) {
        if (p.accountNumber == accountNumber)
            total += p.amount;
    }
    return total;
}

// unique skill list
vector<string> AllPurchases::GetUniqueItems() const {
    vector<string> items;

    for (const auto& p : purchases)
        items.push_back(p.item);

    sort(items.begin(), items.end());
    items.erase(unique(items.begin(), items.end()), items.end());

    return items;
}
