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

	//print and sort
    void PrintAll() const;
    void SortByName(bool ascending);
	void SortByBusiness(bool ascending); //added for business name sort
    
	//add, update, delete
    void AddCustomer(const Customer& c);
    void AddCustomersRecursive();
    void UpdateCustomer(size_t index,  const Customer& updated); 
    void DeleteCustomer(size_t index);
	void UpdateCustomerInteractive(size_t index); //added for interactive update

    
	    
    //helpers
    const Customer& GetCustomerAt(size_t index) const;
    Customer& GetCustomerAt(size_t index);
    int GetCount() const { return (int)customers.size(); }
    int FindByAccount(const string& acct) const;
    
	//account number generator
    string GenerateAccountNumber();

    // file operations
    bool LoadFromFile(const string& filename);
    bool SaveToFile(const string& filename) const;

private:
    vector<Customer> customers;
    int nextAccountNumber;   
};

#endif