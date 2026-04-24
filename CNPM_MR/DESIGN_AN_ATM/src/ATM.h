#ifndef ATM_H
#define ATM_H

#include <memory>
#include <string>
#include "Bank.h"
#include "Device.h"

class ATM {
private:
    std::string atmID;
    std::string location;
    bool poweredOn;

    Bank& bank;
    Screen screen;
    Keypad keypad;
    Printer printer;
    CardReader cardReader;
    CashDispenser cashDispenser;
    DepositSlot depositSlot;

    std::shared_ptr<Customer> currentCustomer;

    void showMainMenu();
    void handleCustomerSession();
    std::shared_ptr<Account> selectOwnAccount();

    void balanceInquiry();
    void withdrawCash();
    void depositCash();
    void depositCheck();
    void transferFunds();

public:
    ATM(const std::string& atmID, const std::string& location, Bank& bank);

    void turnOn();
    void turnOff();
    void run();

    void refillCash(double amount);
    void refillReceipts(int amount);
    void showRemainingCash() const;
};

#endif
