#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>

class Account {
protected:
    std::string accountNumber;
    double balance;

public:
    Account(const std::string& accountNumber, double balance);
    virtual ~Account() = default;

    std::string getAccountNumber() const;
    double getBalance() const;
    virtual std::string getType() const = 0;

    virtual bool withdraw(double amount);
    virtual void deposit(double amount);
};

class CheckingAccount : public Account {
public:
    CheckingAccount(const std::string& accountNumber, double balance);
    std::string getType() const override;
};

class SavingAccount : public Account {
public:
    SavingAccount(const std::string& accountNumber, double balance);
    std::string getType() const override;
};

#endif
