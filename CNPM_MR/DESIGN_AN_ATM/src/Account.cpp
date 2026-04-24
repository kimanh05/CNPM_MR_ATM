#include "Account.h"

Account::Account(const std::string& accountNumber, double balance)
    : accountNumber(accountNumber), balance(balance) {}

std::string Account::getAccountNumber() const {
    return accountNumber;
}

double Account::getBalance() const {
    return balance;
}

bool Account::withdraw(double amount) {
    if (amount <= 0 || amount > balance) {
        return false;
    }
    balance -= amount;
    return true;
}

void Account::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
    }
}

CheckingAccount::CheckingAccount(const std::string& accountNumber, double balance)
    : Account(accountNumber, balance) {}

std::string CheckingAccount::getType() const {
    return "Checking Account";
}

SavingAccount::SavingAccount(const std::string& accountNumber, double balance)
    : Account(accountNumber, balance) {}

std::string SavingAccount::getType() const {
    return "Saving Account";
}
