#include "Customer.h"

Customer::Customer(const std::string& customerID, const std::string& name, std::shared_ptr<Card> card)
    : customerID(customerID), name(name), card(card) {}

std::string Customer::getCustomerID() const {
    return customerID;
}

std::string Customer::getName() const {
    return name;
}

std::shared_ptr<Card> Customer::getCard() const {
    return card;
}

void Customer::addAccount(std::shared_ptr<Account> account) {
    accounts.push_back(account);
}

std::vector<std::shared_ptr<Account>> Customer::getAccounts() const {
    return accounts;
}

std::shared_ptr<Account> Customer::findAccountByNumber(const std::string& accountNumber) const {
    for (const auto& account : accounts) {
        if (account->getAccountNumber() == accountNumber) {
            return account;
        }
    }
    return nullptr;
}

std::shared_ptr<Account> Customer::getCheckingAccount() const {
    for (const auto& account : accounts) {
        if (account->getType() == "Checking Account") {
            return account;
        }
    }
    return nullptr;
}
