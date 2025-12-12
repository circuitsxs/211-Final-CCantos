#pragma once
#ifndef ALLPURCHASES_H
#define ALLPURCHASES_H

#include <string>
#include <vector>
using namespace std;

// purchase data model
struct Purchase {
    string date;
    string accountNumber;
    string item;
    double amount = 0.0;
};

class AllPurchases {
public:
    bool LoadFromFile(const string& filename);
    bool SaveToFile(const string& filename) const;

    void AddPurchase(const Purchase& p);

    vector<Purchase> GetPurchasesForAccount(const string& accountNumber) const;
    double GetTotalForAccount(const string& accountNumber) const;

    vector<string> GetUniqueItems() const;

private:
    vector<Purchase> purchases;
};

#endif
