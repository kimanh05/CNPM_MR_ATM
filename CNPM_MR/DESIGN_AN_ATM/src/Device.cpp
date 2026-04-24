#include "Device.h"
#include "ConsoleStyle.h"
#include <limits>

void Screen::displayMessage(const std::string& message) const {
    std::cout << message;
}

void Screen::displayLine(const std::string& message) const {
    std::cout << message << std::endl;
}

int Keypad::getIntegerInput() const {
    int value;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::cout << "[ERROR] Invalid input. Please enter a number: ";
    }
    return value;
}

double Keypad::getDoubleInput() const {
    double value;
    while (!(std::cin >> value)) {
        std::cout << "Invalid input. Please enter an amount: ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return value;
}

std::string Keypad::getStringInput() const {
    std::string value;
    std::cin >> value;
    return value;
}

Printer::Printer(int receiptCount) : receiptCount(receiptCount) {}

void Printer::printReceipt(const std::string& content) {
    if (receiptCount <= 0) {
        ConsoleStyle::warning("Printer is out of receipts. Receipt cannot be printed.");
        return;
    }

    --receiptCount;
    ConsoleStyle::section("TRANSACTION RECEIPT");
    std::cout << content << std::endl;
    ConsoleStyle::line('-', 60);
    ConsoleStyle::blank();
}

void Printer::refillReceipts(int amount) {
    if (amount > 0) {
        receiptCount += amount;
    }
}

int Printer::getReceiptCount() const {
    return receiptCount;
}

void CardReader::readCard() const {
    ConsoleStyle::info("Card reader is reading the card...");
}

void CardReader::ejectCard() const {
    ConsoleStyle::info("Card has been ejected.");
}

CashDispenser::CashDispenser(double initialCash) : availableCash(initialCash) {}

bool CashDispenser::canDispense(double amount) const {
    return amount > 0 && amount <= availableCash;
}

bool CashDispenser::dispenseCash(double amount) {
    if (!canDispense(amount)) {
        return false;
    }

    availableCash -= amount;
    ConsoleStyle::success("Cash dispenser dispensed: " + ConsoleStyle::money(amount));
    return true;
}

void CashDispenser::refillCash(double amount) {
    if (amount > 0) {
        availableCash += amount;
    }
}

double CashDispenser::getAvailableCash() const {
    return availableCash;
}

void DepositSlot::acceptCashDeposit() const {
    std::cout << "Cash deposit has been accepted by deposit slot.\n";
}

void DepositSlot::acceptCheckDeposit() const {
    std::cout << "Check deposit has been accepted by deposit slot.\n";
}
