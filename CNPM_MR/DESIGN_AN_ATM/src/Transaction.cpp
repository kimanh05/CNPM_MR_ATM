#include "Transaction.h"
#include <sstream>

Transaction::Transaction(Bank& bank, Screen& screen, Printer& printer)
    : bank(bank), screen(screen), printer(printer) {}

BalanceInquiry::BalanceInquiry(Bank& bank, Screen& screen, Printer& printer, std::shared_ptr<Account> account)
    : Transaction(bank, screen, printer), account(account) {}

void BalanceInquiry::execute() {
    if (!account) {
        screen.displayLine("Account not found.");
        return;
    }

    std::ostringstream receipt;
    receipt << "Balance Inquiry\n"
            << "Account: " << account->getAccountNumber() << "\n"
            << "Type: " << account->getType() << "\n"
            << "Current balance: $" << account->getBalance();

    screen.displayLine(receipt.str());
    printer.printReceipt(receipt.str());
    bank.addLog("Balance Inquiry on account " + account->getAccountNumber());
}

Withdraw::Withdraw(Bank& bank, Screen& screen, Printer& printer,
                   std::shared_ptr<Account> account, CashDispenser& cashDispenser, double amount)
    : Transaction(bank, screen, printer), account(account), cashDispenser(cashDispenser), amount(amount) {}

void Withdraw::execute() {
    if (!account) {
        screen.displayLine("Checking account not found. Withdrawal is only available for checking accounts.");
        return;
    }

    if (!cashDispenser.canDispense(amount)) {
        screen.displayLine("ATM does not have enough cash or amount is invalid.");
        bank.addLog("Withdraw failed: ATM cash unavailable");
        return;
    }

    if (!account->withdraw(amount)) {
        screen.displayLine("Withdrawal failed. Insufficient account balance or invalid amount.");
        bank.addLog("Withdraw failed on account " + account->getAccountNumber());
        return;
    }

    cashDispenser.dispenseCash(amount);

    std::ostringstream receipt;
    receipt << "Withdraw Cash\n"
            << "Account: " << account->getAccountNumber() << "\n"
            << "Amount: $" << amount << "\n"
            << "Remaining balance: $" << account->getBalance();

    screen.displayLine("Withdrawal completed successfully.");
    printer.printReceipt(receipt.str());
    bank.addLog("Withdraw $" + std::to_string(amount) + " from account " + account->getAccountNumber());
}

DepositCash::DepositCash(Bank& bank, Screen& screen, Printer& printer,
                         std::shared_ptr<Account> account, DepositSlot& depositSlot, double amount)
    : Transaction(bank, screen, printer), account(account), depositSlot(depositSlot), amount(amount) {}

void DepositCash::execute() {
    if (!account || amount <= 0) {
        screen.displayLine("Cash deposit failed. Invalid account or amount.");
        return;
    }

    depositSlot.acceptCashDeposit();
    account->deposit(amount);

    std::ostringstream receipt;
    receipt << "Deposit Cash\n"
            << "Account: " << account->getAccountNumber() << "\n"
            << "Amount: $" << amount << "\n"
            << "New balance: $" << account->getBalance();

    screen.displayLine("Cash deposit completed successfully.");
    printer.printReceipt(receipt.str());
    bank.addLog("Deposit cash $" + std::to_string(amount) + " to account " + account->getAccountNumber());
}

DepositCheck::DepositCheck(Bank& bank, Screen& screen, Printer& printer,
                           std::shared_ptr<Account> account, DepositSlot& depositSlot, double amount)
    : Transaction(bank, screen, printer), account(account), depositSlot(depositSlot), amount(amount) {}

void DepositCheck::execute() {
    if (!account || amount <= 0) {
        screen.displayLine("Check deposit failed. Invalid account or amount.");
        return;
    }

    depositSlot.acceptCheckDeposit();

    std::ostringstream info;
    info << "Account " << account->getAccountNumber() << ", amount $" << amount;
    bank.addPendingCheckDeposit(info.str());

    std::ostringstream receipt;
    receipt << "Deposit Check\n"
            << "Account: " << account->getAccountNumber() << "\n"
            << "Amount: $" << amount << "\n"
            << "Status: Pending manual verification. Balance is not updated immediately.";

    screen.displayLine("Check deposit recorded. It will be added after bank approval.");
    printer.printReceipt(receipt.str());
}

Transfer::Transfer(Bank& bank, Screen& screen, Printer& printer,
                   std::shared_ptr<Account> sourceAccount, std::shared_ptr<Account> destinationAccount, double amount)
    : Transaction(bank, screen, printer), sourceAccount(sourceAccount), destinationAccount(destinationAccount), amount(amount) {}

void Transfer::execute() {
    if (!sourceAccount || !destinationAccount || amount <= 0) {
        screen.displayLine("Transfer failed. Invalid account or amount.");
        return;
    }

    if (!sourceAccount->withdraw(amount)) {
        screen.displayLine("Transfer failed. Insufficient balance.");
        bank.addLog("Transfer failed from account " + sourceAccount->getAccountNumber());
        return;
    }

    destinationAccount->deposit(amount);

    std::ostringstream receipt;
    receipt << "Transfer Funds\n"
            << "From: " << sourceAccount->getAccountNumber() << "\n"
            << "To: " << destinationAccount->getAccountNumber() << "\n"
            << "Amount: $" << amount << "\n"
            << "Remaining balance: $" << sourceAccount->getBalance();

    screen.displayLine("Transfer completed successfully.");
    printer.printReceipt(receipt.str());
    bank.addLog("Transfer $" + std::to_string(amount) + " from " + sourceAccount->getAccountNumber() +
                " to " + destinationAccount->getAccountNumber());
}
