#pragma once
#ifndef ALLPURCHASES_H
#define ALLPURCHASES_H

#include <string>
#include <vector>
using namespace std;

// single purchase record
struct Purchase {
    string accountNumber;
    string item;
    string date;
    double amount = 0.0;
};

class AllPurchases {
public:
    AllPurchases() = default;
    ~AllPurchases() = default;  // not required but included

    // load all purchases from file
    bool LoadFromFile(const string& filename);

    // save all purchases to file
    bool SaveToFile(const string& filename) const;

    // add a new purchase
    void AddPurchase(const Purchase& p);

    // get purchases for a specific account
    vector<Purchase> GetPurchasesForAccount(const string& accountNumber) const;

    // compute total spend
    double GetTotalForAccount(const string& accountNumber) const;

private:
    vector<Purchase> purchases;
};

#endif
