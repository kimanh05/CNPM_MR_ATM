#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <memory>
#include <string>
#include "Account.h"
#include "Bank.h"
#include "Device.h"

class Transaction {
protected:
    Bank& bank;
    Screen& screen;
    Printer& printer;

public:
    Transaction(Bank& bank, Screen& screen, Printer& printer);
    virtual ~Transaction() = default;
    virtual void execute() = 0;
};

class BalanceInquiry : public Transaction {
private:
    std::shared_ptr<Account> account;

public:
    BalanceInquiry(Bank& bank, Screen& screen, Printer& printer, std::shared_ptr<Account> account);
    void execute() override;
};

class Withdraw : public Transaction {
private:
    std::shared_ptr<Account> account;
    CashDispenser& cashDispenser;
    double amount;

public:
    Withdraw(Bank& bank, Screen& screen, Printer& printer,
             std::shared_ptr<Account> account, CashDispenser& cashDispenser, double amount);
    void execute() override;
};

class DepositCash : public Transaction {
private:
    std::shared_ptr<Account> account;
    DepositSlot& depositSlot;
    double amount;

public:
    DepositCash(Bank& bank, Screen& screen, Printer& printer,
                std::shared_ptr<Account> account, DepositSlot& depositSlot, double amount);
    void execute() override;
};

class DepositCheck : public Transaction {
private:
    std::shared_ptr<Account> account;
    DepositSlot& depositSlot;
    double amount;

public:
    DepositCheck(Bank& bank, Screen& screen, Printer& printer,
                 std::shared_ptr<Account> account, DepositSlot& depositSlot, double amount);
    void execute() override;
};

class Transfer : public Transaction {
private:
    std::shared_ptr<Account> sourceAccount;
    std::shared_ptr<Account> destinationAccount;
    double amount;

public:
    Transfer(Bank& bank, Screen& screen, Printer& printer,
             std::shared_ptr<Account> sourceAccount, std::shared_ptr<Account> destinationAccount, double amount);
    void execute() override;
};

#endif
