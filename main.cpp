#include "bankAccount.h"
#include <vector>

bankAccount::bankAccount() {
	accountNumber = new std::string("000");
	accountHolderName = "New Account";
	balance = 0.0;
}

bankAccount::bankAccount(std::string accNum, std::string name, double bal) {
	accountNumber = new std::string(accNum);
	accountHolderName = name;
	balance = bal;
}

//Rule of Three
bankAccount::~bankAccount() {
	delete accountNumber;
}

bankAccount::bankAccount(const bankAccount& other) {
	accountNumber = new std::string(*other.accountNumber);
	accountHolderName = other.accountHolderName;
	balance = other.balance;
}

bankAccount& bankAccount::operator=(const bankAccount& other) {
	if (this != &other) {
		delete accountNumber;
		accountNumber = new std::string(*other.accountNumber);
		accountHolderName = other.accountHolderName;
		balance = other.balance;
	}
	return *this;
}
//******OPERATOR OVERLOADING
//Operator += (Deposit)
bankAccount& bankAccount::operator+=(double amount) {
	if (amount > 0) {
		this->balance += amount;
	}
	return *this;
}

//Operator -= (Withdraw)
bankAccount& bankAccount::operator-=(double amount) {
	if (amount > 0 && amount <= this->balance) {
		this->balance -= amount;
	}
	else {
		std::cout << "Insufficient funds or invalid amount. " << std::endl;
	}
	return *this;
}
// Compare if same accounts by number
bool bankAccount::operator==(const bankAccount& other) const {
	return *this->accountNumber == *other.accountNumber;
}

// Compare who has less money
bool bankAccount::operator<(const bankAccount& other) const {
	return this->balance < other.balance;
}

// Compare who has more money
bool bankAccount::operator>(const bankAccount& other) const {
	return this->balance > other.balance;
}

//****STATIC UTILITIES
//Print the details of any bank acc.
void bankAccount::printAccount(const bankAccount& account) {
	std::cout << "\n--- Account Details ---" << std::endl;
	std::cout << "Number: " << *account.accountNumber << std::endl;
	std::cout << "Holder: " << account.accountHolderName << std::endl;
	std::cout << "Balance: $" << account.balance << std::endl;
}

//Create a new acct
bankAccount bankAccount::createAccountFromInput() {
	std::string num, name;
	double bal;
	std::cout << "Enter Account Number: "; std::cin >> num;
	std::cout << "Enter Holder Name: "; std::cin >> name;
	std::cout << "Enter Initial Balance: $"; std::cin >> bal;
	return bankAccount(num, name, bal);
}

//*****MAIN FUNCTION
int main() {
	std::vector<bankAccount> myAccounts;
	int choice = 0;

	while (choice != 5) {
		std::cout << "\n1. Add Account\n2. View All Accounts\n3. Deposit (+=)\n4. Compare (><)\n5. Exit\nSelection: ";
		if (!(std::cin >> choice)) {
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			continue;
		}

		switch (choice) {
		case 1:
			myAccounts.push_back(bankAccount::createAccountFromInput());
			break;
		case 2:
			for (const auto& acc : myAccounts) {
				bankAccount::printAccount(acc);
			}
			break;
		case 3:
			if (!myAccounts.empty()) {
				double dep;
				std::cout << "Amount to deposit in the first account: "; std::cin >> dep;
				myAccounts[0] += dep;
				std::cout << "New balance: $" << myAccounts[0].getBalance() << std::endl;
			}
			else {
				std::cout << "No accounts available.\n";
			}
			break;
		case 4:
			if (myAccounts.size() >= 2) {
				if (myAccounts[0] > myAccounts[1])
					std::cout << "Account 1 has more balance than Account 2.\n";
				else
					std::cout << "Account 2 has more or equal balance than Account 1.\n";
			}
			else {
				std::cout << "Need at least 2 accounts to compare.\n";
			}
			break;
		case 5:
			std::cout << "Goodbye!\n";
			break;
		default:
			std::cout << "Invalid option.\n";
		}
	}
	return 0;
}