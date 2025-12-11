#include "AllPurchases.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <limits> 

using namespace std;

//adding that trim helper again

static string Trim(const string& s) {
    size_t start = s.find_first_not_of(" \t");
    size_t end = s.find_last_not_of(" \t");
    if (start == string::npos) return "";
    return s.substr(start, end - start + 1);
}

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

        getline(ss, p.accountNumber, ','); p.accountNumber = Trim(p.accountNumber);
        getline(ss, p.item, ',');          p.item = Trim(p.item);
        getline(ss, p.date, ',');          p.date = Trim(p.date);

        string amountStr;
        getline(ss, amountStr, ',');
        amountStr = Trim(amountStr);

		//Safe stod conversion - research wtf is this later
        try {
            p.amount = stod(amountStr);
        }
        catch (...) {
            p.amount = 0.0;
        }

        purchases.push_back(p);
    }

    cout << "Loaded " << purchases.size() << " purchases.\n";
    return true;
}
bool AllPurchases::SaveToFile(const string& filename) {
    string finalName = filename;
    if (finalName.find('.') == string::npos) finalName += ".csv";

    ofstream outFile(finalName);
    if (!outFile.is_open()) {
        cout << "Error\n";
        return false;
    }

    for (const auto& p : purchases) {
        outFile << p.accountNumber << ","
                << p.date << ","
                << p.item << ","
                << p.amount << "\n";
    }

    cout << "Purchases Saved to: " << finalName << "\n";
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