#pragma once
#ifndef ALLCUSTOMERS_H
#define ALLCUSTOMERS_H

#include <string>
#include <vector>
using namespace std;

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
    AllCustomers(); //constructor

    void PrintAll() const;
    void SortByName(bool ascending);
    void AddCustomersRecursive();
    
	//add, update, delete
    void AddCustomer(const Customer& c);
    void UpdateCustomer(size_t index,  const Customer& updated);
    void DeleteCustomer(size_t index);
    
	//find by account number- not sure if needed
	int FindByAccount(const string& accountNumber) const;
    int GetCount() const { return static_cast<int>(customers.size()); }
    
    // account number generator
    string GenerateAccountNumber();

    //chatgpt recommended adding these below to correct and get my code working
    const Customer& GetCustomerAt(size_t index) const;
    Customer& GetCustomerAt(size_t index);
      
    // file operations
    bool LoadFromFile(const string& filename);
    bool SaveToFile(const string& filename) const;

private:
    vector<Customer> customers;
    int nextAccountNumber;   
};

#endif