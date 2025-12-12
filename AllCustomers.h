#pragma once
#ifndef ALLCUSTOMERS_H
#define ALLCUSTOMERS_H

#include <string>
#include <vector>
using namespace std;

// customer data model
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
    AllCustomers();                     // constructor
    ~AllCustomers();                    // destructor

    // file operations
    bool LoadFromFile(const string& filename);
    bool SaveToFile(const string& filename) const;

    // add, update, delete
    void AddCustomer(const Customer& c);
    void AddCustomersRecursive();
    void UpdateCustomer(size_t index, const Customer& updated);
    void UpdateCustomerInteractive(size_t index);
    void DeleteCustomer(size_t index);

    // helpers
    const Customer& GetCustomerAt(size_t index) const;
    Customer& GetCustomerAt(size_t index);
    int GetCount() const { return (int)customers.size(); }
    int FindByAccount(const string& acct) const;

    // sorting
    void SortByName(bool ascending);
    void SortByBusiness(bool ascending);

    // account number generator
    string GenerateAccountNumber();

    // print list
    void PrintAll() const;

private:
    vector<Customer> customers;
    int nextAccountNumber;
};

#endif
