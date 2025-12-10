#pragma once
#ifndef ALLPURCHASES_H
#define ALLPURCHASES_H

#include <string>
#include <vector>
using namespace std;

//single purchase record
struct Purchase {
    string accountNumber;
    string item;
    string date;   
    double amount = 0.0;
};

class AllCustomers;  

//all customer purchases

class AllPurchases {
public:
    AllPurchases() = default;

    // load from file
    bool LoadFromFile(const string& filename);

    // save to file
    bool SaveToFile(const string& filename) const;

    //  add a purchase
    void AddPurchase(const Purchase& p);

    // get all purchases for one account
    vector<Purchase> GetPurchasesForAccount(const string& accountNumber) const;

    // compute total spend for one account
    double GetTotalForAccount(const string& accountNumber) const;

private:
    vector<Purchase> purchases;
};

#endif