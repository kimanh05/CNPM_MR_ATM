#ifndef BANK_H
#define BANK_H

#include <memory>
#include <string>
#include <vector>
#include "Customer.h"

class Bank {
private:
    std::string bankName;
    std::vector<std::shared_ptr<Customer>> customers;
    std::vector<std::string> transactionLog;
    std::vector<std::string> pendingCheckDeposits;

public:
    Bank(const std::string& bankName);

    void addCustomer(std::shared_ptr<Customer> customer);
    std::shared_ptr<Customer> authenticate(const std::string& cardNumber, const std::string& pin);
    std::shared_ptr<Customer> findCustomerByCardNumber(const std::string& cardNumber) const;
    std::shared_ptr<Account> findAccountGlobally(const std::string& accountNumber) const;

    void addLog(const std::string& log);
    void addPendingCheckDeposit(const std::string& info);
    void printTransactionLog() const;
    void printDepositReport() const;
    void printWithdrawalReport() const;
};

#endif
