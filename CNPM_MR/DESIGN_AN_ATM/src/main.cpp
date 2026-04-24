#include <iostream>
#include <memory>
#include "ATM.h"
#include "Account.h"
#include "Bank.h"
#include "Card.h"
#include "Customer.h"

int main() {
    Bank bank("HCMUT Bank");

    auto card1 = std::make_shared<Card>("1111", "1234");
    auto customer1 = std::make_shared<Customer>("C001", "Nguyen Van A", card1);
    customer1->addAccount(std::make_shared<CheckingAccount>("CHK001", 2000.0));
    customer1->addAccount(std::make_shared<SavingAccount>("SAV001", 5000.0));
    bank.addCustomer(customer1);

    auto card2 = std::make_shared<Card>("2222", "5678");
    auto customer2 = std::make_shared<Customer>("C002", "Tran Thi B", card2);
    customer2->addAccount(std::make_shared<CheckingAccount>("CHK002", 3000.0));
    customer2->addAccount(std::make_shared<SavingAccount>("SAV002", 8000.0));
    bank.addCustomer(customer2);

    ATM atm("ATM001", "HCMUT Campus", bank);
    atm.turnOn();
    atm.run();

    return 0;
}
