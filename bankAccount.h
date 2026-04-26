#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H
#include <iostream>
#include <string> 

//Defining 
class bankAccount {
private:
	std::string* accountNumber;
	std::string accountHolderName;
	double balance;

public: //Default constructor
	bankAccount();
	bankAccount(std::string accNum, std::string name, double bal);

		//Rule of three
		~bankAccount(); //destructor
	bankAccount(const bankAccount& other); //to copy constructor
	bankAccount& operator=(const bankAccount& other); //copy assigment operator

	//Operator overloading
	bankAccount& operator+=(double amount);
	bankAccount& operator-=(double amount);
	bool operator==(const bankAccount& other) const;
	bool operator<(const bankAccount& other) const;
	bool operator>(const bankAccount& other) const;

	//Static utilities
	static void printAccount(const bankAccount& account);
	static bankAccount createAccountFromInput();

	//Getters
	std::string getAccountHolderName() const { return accountHolderName; }
	double getBalance() const { return balance; }
};
#endif


