#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <memory>
#include <string>
#include <vector>
#include "Account.h"
#include "Card.h"

class Customer {
private:
    std::string customerID;
    std::string name;
    std::shared_ptr<Card> card;
    std::vector<std::shared_ptr<Account>> accounts;

public:
    Customer(const std::string& customerID, const std::string& name, std::shared_ptr<Card> card);

    std::string getCustomerID() const;
    std::string getName() const;
    std::shared_ptr<Card> getCard() const;

    void addAccount(std::shared_ptr<Account> account);
    std::vector<std::shared_ptr<Account>> getAccounts() const;
    std::shared_ptr<Account> findAccountByNumber(const std::string& accountNumber) const;
    std::shared_ptr<Account> getCheckingAccount() const;
};

#endif
