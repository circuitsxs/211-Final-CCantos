#pragma once
#ifndef ALLCUSTOMERS_H
#define ALLCUSTOMERS_H

#include <string>
#include <vector>
using namespace std;

#include "AllPurchases.h"

struct Customer {
    string firstName;
    string lastName;
    string businessName;
    string accountNumber;    
    string streetAddress;
    string city;
    string state;
    string zipCode;
    string phoneNumber;
    string email;
};

class AllCustomers {
public:
    AllCustomers();

    void PrintAll() const;
    void SortByName(bool ascending);
    void AddCustomersRecursive();
   
    
private:
    vector<Customer> customers;
    int nextAccountNumber;   
};

#endif