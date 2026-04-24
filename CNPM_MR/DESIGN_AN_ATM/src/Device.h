#ifndef DEVICE_H
#define DEVICE_H

#include <iostream>
#include <string>

class Screen {
public:
    void displayMessage(const std::string& message) const;
    void displayLine(const std::string& message) const;
};

class Keypad {
public:
    int getIntegerInput() const;
    double getDoubleInput() const;
    std::string getStringInput() const;
};

class Printer {
private:
    int receiptCount;

public:
    Printer(int receiptCount = 20);
    void printReceipt(const std::string& content);
    void refillReceipts(int amount);
    int getReceiptCount() const;
};

class CardReader {
public:
    void readCard() const;
    void ejectCard() const;
};

class CashDispenser {
private:
    double availableCash;

public:
    CashDispenser(double initialCash = 10000.0);
    bool canDispense(double amount) const;
    bool dispenseCash(double amount);
    void refillCash(double amount);
    double getAvailableCash() const;
};

class DepositSlot {
public:
    void acceptCashDeposit() const;
    void acceptCheckDeposit() const;
};

#endif
