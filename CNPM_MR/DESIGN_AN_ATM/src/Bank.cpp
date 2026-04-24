#include "Bank.h"
#include <iostream>

Bank::Bank(const std::string& bankName) : bankName(bankName) {}

void Bank::addCustomer(std::shared_ptr<Customer> customer) {
    customers.push_back(customer);
}

std::shared_ptr<Customer> Bank::authenticate(const std::string& cardNumber, const std::string& pin) {
    auto customer = findCustomerByCardNumber(cardNumber);
    if (customer && customer->getCard()->validatePIN(pin)) {
        addLog("Authentication successful for card " + cardNumber);
        return customer;
    }
    addLog("Authentication failed for card " + cardNumber);
    return nullptr;
}

std::shared_ptr<Customer> Bank::findCustomerByCardNumber(const std::string& cardNumber) const {
    for (const auto& customer : customers) {
        if (customer->getCard()->getCardNumber() == cardNumber) {
            return customer;
        }
    }
    return nullptr;
}

std::shared_ptr<Account> Bank::findAccountGlobally(const std::string& accountNumber) const {
    for (const auto& customer : customers) {
        auto account = customer->findAccountByNumber(accountNumber);
        if (account) {
            return account;
        }
    }
    return nullptr;
}

void Bank::addLog(const std::string& log) {
    transactionLog.push_back(log);
}

void Bank::addPendingCheckDeposit(const std::string& info) {
    pendingCheckDeposits.push_back(info);
    addLog("Pending check deposit recorded: " + info);
}

void Bank::printTransactionLog() const {
    std::cout << "\n===== TRANSACTION LOG =====\n";
    if (transactionLog.empty()) {
        std::cout << "No transaction log available.\n";
    }
    for (const auto& log : transactionLog) {
        std::cout << "- " << log << std::endl;
    }
}

void Bank::printDepositReport() const {
    std::cout << "\n===== DEPOSIT REPORT =====\n";
    if (pendingCheckDeposits.empty()) {
        std::cout << "No pending check deposits.\n";
    } else {
        std::cout << "Pending check deposits requiring manual verification:\n";
        for (const auto& deposit : pendingCheckDeposits) {
            std::cout << "- " << deposit << std::endl;
        }
    }
}

void Bank::printWithdrawalReport() const {
    std::cout << "\n===== WITHDRAWAL REPORT =====\n";
    bool found = false;
    for (const auto& log : transactionLog) {
        if (log.find("Withdraw") != std::string::npos) {
            std::cout << "- " << log << std::endl;
            found = true;
        }
    }
    if (!found) {
        std::cout << "No withdrawal transactions.\n";
    }
}
