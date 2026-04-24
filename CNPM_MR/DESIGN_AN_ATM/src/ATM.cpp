#include "ATM.h"
#include "Transaction.h"
#include "ConsoleStyle.h"
#include <iostream>

ATM::ATM(const std::string& atmID, const std::string& location, Bank& bank)
    : atmID(atmID), location(location), poweredOn(false), bank(bank), printer(10), cashDispenser(5000.0) {}

void ATM::turnOn() {
    poweredOn = true;
    screen.displayLine("ATM is turned ON.");
}

void ATM::turnOff() {
    if (currentCustomer) {
        screen.displayLine("ATM cannot be turned off while serving a customer.");
        return;
    }
    poweredOn = false;
    screen.displayLine("ATM is turned OFF.");
}

void ATM::run() {
    if (!poweredOn) {
        screen.displayLine("ATM is currently OFF.");
        return;
    }

    int choice;
    do {
            ConsoleStyle::title("ATM MACHINE SYSTEM");
            ConsoleStyle::menuItem(1, "Customer session");
            ConsoleStyle::menuItem(2, "Operator - Refill cash");
            ConsoleStyle::menuItem(3, "Operator - Refill printer receipts");
            ConsoleStyle::menuItem(4, "Manager - Show remaining ATM cash");
            ConsoleStyle::menuItem(5, "Manager - Print transaction log");
            ConsoleStyle::menuItem(6, "Manager - Print deposit report");
            ConsoleStyle::menuItem(7, "Manager - Print withdrawal report");
            ConsoleStyle::menuExit("Exit program");
            ConsoleStyle::line('-', 60);
            ConsoleStyle::prompt("Choose an option: ");
            choice = keypad.getIntegerInput();

        switch (choice) {
            case 1:
                handleCustomerSession();
                break;
            case 2: {
                screen.displayMessage("Enter cash amount to refill: $");
                double amount = keypad.getDoubleInput();
                refillCash(amount);
                break;
            }
            case 3: {
                screen.displayMessage("Enter number of receipts to refill: ");
                int amount = keypad.getIntegerInput();
                refillReceipts(amount);
                break;
            }
            case 4:
                showRemainingCash();
                break;
            case 5:
                bank.printTransactionLog();
                break;
            case 6:
                bank.printDepositReport();
                break;
            case 7:
                bank.printWithdrawalReport();
                break;
            case 0:
                screen.displayLine("Program ended.");
                break;
            default:
                screen.displayLine("Invalid option.");
        }
    } while (choice != 0);
}

void ATM::handleCustomerSession() {
ConsoleStyle::section("CUSTOMER AUTHENTICATION");
cardReader.readCard();

ConsoleStyle::prompt("Enter card number: ");
std::string cardNumber = keypad.getStringInput();

    int attempts = 0;
    currentCustomer = nullptr;

    while (attempts < 3 && !currentCustomer) {
        screen.displayMessage("Enter PIN: ");
        std::string pin = keypad.getStringInput();
        currentCustomer = bank.authenticate(cardNumber, pin);

        if (!currentCustomer) {
            ++attempts;
            screen.displayLine("Authentication failed.");
        }
    }

    if (!currentCustomer) {
        auto customer = bank.findCustomerByCardNumber(cardNumber);
        if (customer) {
            customer->getCard()->blockCard();
        }
        screen.displayLine("Too many failed attempts. Card is blocked if it exists.");
        cardReader.ejectCard();
        return;
    }

    screen.displayLine("Authentication successful. Welcome, " + currentCustomer->getName() + ".");

    int choice;
    do {
        showMainMenu();
        choice = keypad.getIntegerInput();

        switch (choice) {
            case 1:
                balanceInquiry();
                break;
            case 2:
                withdrawCash();
                break;
            case 3:
                depositCash();
                break;
            case 4:
                depositCheck();
                break;
            case 5:
                transferFunds();
                break;
            case 0:
                screen.displayLine("Ending session...");
                break;
            default:
                screen.displayLine("Invalid option.");
        }
    } while (choice != 0);

    currentCustomer = nullptr;
    cardReader.ejectCard();
}

void ATM::showMainMenu() {
        ConsoleStyle::section("CUSTOMER TRANSACTION MENU");
        ConsoleStyle::menuItem(1, "Balance Inquiry");
        ConsoleStyle::menuItem(2, "Withdraw Cash");
        ConsoleStyle::menuItem(3, "Deposit Cash");
        ConsoleStyle::menuItem(4, "Deposit Check");
        ConsoleStyle::menuItem(5, "Transfer Funds");
        ConsoleStyle::menuExit("Cancel / End Session");
        ConsoleStyle::line('-', 60);
        ConsoleStyle::prompt("Choose a transaction: ");
}

std::shared_ptr<Account> ATM::selectOwnAccount() {
    auto accounts = currentCustomer->getAccounts();
    if (accounts.empty()) {
        screen.displayLine("No accounts available.");
        return nullptr;
    }

    screen.displayLine("Select account:");
    for (size_t i = 0; i < accounts.size(); ++i) {
        std::cout << i + 1 << ". " << accounts[i]->getType()
                  << " - " << accounts[i]->getAccountNumber() << std::endl;
    }
    screen.displayMessage("Choice: ");
    int choice = keypad.getIntegerInput();

    if (choice < 1 || choice > static_cast<int>(accounts.size())) {
        screen.displayLine("Invalid account selection.");
        return nullptr;
    }
    return accounts[choice - 1];
}

void ATM::balanceInquiry() {
    auto account = selectOwnAccount();
    BalanceInquiry transaction(bank, screen, printer, account);
    transaction.execute();
}

void ATM::withdrawCash() {
    auto account = currentCustomer->getCheckingAccount();
    screen.displayMessage("Enter withdrawal amount: $");
    double amount = keypad.getDoubleInput();

    Withdraw transaction(bank, screen, printer, account, cashDispenser, amount);
    transaction.execute();
}

void ATM::depositCash() {
    auto account = selectOwnAccount();
    screen.displayMessage("Enter cash deposit amount: $");
    double amount = keypad.getDoubleInput();

    DepositCash transaction(bank, screen, printer, account, depositSlot, amount);
    transaction.execute();
}

void ATM::depositCheck() {
    auto account = selectOwnAccount();
    screen.displayMessage("Enter check amount: $");
    double amount = keypad.getDoubleInput();

    DepositCheck transaction(bank, screen, printer, account, depositSlot, amount);
    transaction.execute();
}

void ATM::transferFunds() {
    auto sourceAccount = selectOwnAccount();
    screen.displayMessage("Enter destination account number: ");
    std::string destinationNumber = keypad.getStringInput();
    auto destinationAccount = bank.findAccountGlobally(destinationNumber);

    screen.displayMessage("Enter transfer amount: $");
    double amount = keypad.getDoubleInput();

    Transfer transaction(bank, screen, printer, sourceAccount, destinationAccount, amount);
    transaction.execute();
}

void ATM::refillCash(double amount) {
    cashDispenser.refillCash(amount);
    bank.addLog("Operator refilled ATM cash: $" + std::to_string(amount));
    screen.displayLine("ATM cash has been refilled.");
}

void ATM::refillReceipts(int amount) {
    printer.refillReceipts(amount);
    bank.addLog("Operator refilled printer receipts: " + std::to_string(amount));
    screen.displayLine("Printer receipts have been refilled.");
}

void ATM::showRemainingCash() const {
    std::cout << "Remaining ATM cash: $" << cashDispenser.getAvailableCash() << std::endl;
}
