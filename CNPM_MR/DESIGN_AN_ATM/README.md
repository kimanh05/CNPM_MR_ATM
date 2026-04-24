# ATM System - OOP Implementation

## 1. Introduction

This project implements a simplified Automated Teller Machine (ATM) system using Object-Oriented Programming (OOP) in C++. The goal of this project is to model the core components and behaviors of an ATM system based on software engineering design principles.

The system does not include any graphical user interface or database integration. Instead, it focuses on clean class design, system interaction, and simulation through a console-based interface.

---

## 2. Technologies Used

- C++ (C++17 standard)
- Console-based interface (CLI)
- Object-Oriented Design (Inheritance, Polymorphism, Encapsulation)

---

## 3. System Overview

The system simulates an ATM environment with three main actors:

- Customer
- Operator
- Bank Manager

Each actor interacts with the ATM system to perform different operations.

---

## 4. Implemented Features

### 4.1 Customer Operations

- Insert card and authenticate using PIN
- View account balance (Checking / Saving)
- Withdraw cash (from Checking account only)
- Deposit cash (immediate balance update)
- Deposit check (pending verification, not added immediately)
- Transfer funds to another account
- End session and eject card

---

### 4.2 Operator Operations

- Refill ATM cash
- Refill printer receipts

---

### 4.3 Bank Manager Operations

- View remaining ATM cash
- Print transaction logs
- Print deposit report (including pending check deposits)
- Print withdrawal report

---

## 5. System Flow

### 5.1 Authentication

1. Customer inserts card
2. System reads card number
3. Customer enters PIN
4. System verifies credentials with the Bank
5. If successful → access granted
6. If failed → retry (max 3 attempts, then card is blocked)

---

### 5.2 Transactions

After authentication, customers can perform:

#### Balance Inquiry
- Select account
- Display balance
- Print receipt

#### Withdraw Cash
- Input amount
- Validate sufficient balance
- Dispense cash
- Update account and ATM balance
- Print receipt

#### Deposit Cash
- Input amount
- Add directly to account balance
- Print receipt

#### Deposit Check
- Input amount
- Store as pending (not added immediately)
- Print receipt with pending status

#### Transfer Funds
- Select source account
- Enter destination account number
- Enter amount
- Validate transaction
- Update balances if valid

---

## 6. Project Structure

```text
DESIGN_AN_ATM/
├── README.md
├── Makefile
└── src/
    ├── main.cpp
    ├── ATM.h / ATM.cpp
    ├── Bank.h / Bank.cpp
    ├── Customer.h / Customer.cpp
    ├── Card.h / Card.cpp
    ├── Account.h / Account.cpp
    ├── Transaction.h / Transaction.cpp
    ├── Device.h / Device.cpp
    ├── ConsoleStyle.h
```

---

## 7. Core Classes

### ATM
Controls the overall system workflow, including user sessions, authentication, and transaction handling.

### Bank
Manages customers, accounts, authentication, transaction logs, and pending deposits.

### Customer
Stores customer information, associated card, and account list.

### Card
Represents an ATM card, including card number, PIN, and blocked status.

### Account
Base class for bank accounts.

Derived classes:
- CheckingAccount
- SavingAccount

### Transaction
Abstract base class for all transactions.

Derived classes:
- BalanceInquiry
- Withdraw
- DepositCash
- DepositCheck
- Transfer

### Device (Hardware Simulation)

- Screen
- Keypad
- Printer
- CardReader
- CashDispenser
- DepositSlot

---

## 8. Console Interface

The system uses a structured console UI with:

- Clear menus
- Section dividers
- Status messages (INFO / SUCCESS / ERROR)
- Receipt formatting

This improves usability while staying within assignment constraints.

---

## 9. Compilation and Execution

### Using Makefile

```bash
make
./atm
```

Or:

```bash
make run
```

---

### Manual Compilation

```bash
g++ -std=c++17 src/*.cpp -o atm
./atm
```

---

### Windows PowerShell

```powershell
g++ -std=c++17 src/*.cpp -o atm.exe
./atm.exe
```

---

## 10. Sample Test Data

### Customer 1

- Card: 1111
- PIN: 1234
- Checking: CHK001 ($2000)
- Saving: SAV001 ($5000)

### Customer 2

- Card: 2222
- PIN: 5678
- Checking: CHK002 ($3000)
- Saving: SAV002 ($8000)

---

## 11. Design Notes

- Console-based simulation only (no GUI, no database)
- Focus on OOP design and system modeling
- Deposit Check does NOT update balance immediately
- Withdraw is limited to Checking account
- Maximum 3 PIN attempts before card is blocked
- Includes input validation and error handling

---

## 12. Design Decisions

This system follows Object-Oriented Design principles to ensure modularity, scalability, and maintainability.

- The Transaction class is designed as an abstract base class to allow extensibility for different types of transactions (e.g., Withdraw, Deposit, Transfer). This follows the Open/Closed Principle.

- The Account class is generalized and extended into CheckingAccount and SavingAccount to reflect real-world banking systems.

- The separation between ATM and Bank classes ensures that the ATM only handles interaction logic, while the Bank manages data and validation.

- Device-related classes (CardReader, CashDispenser, etc.) are separated to simulate real ATM hardware components and improve modular design.

- Deposit Check is implemented as a pending transaction instead of immediately updating balance to reflect real-world banking verification processes.

- Console-based UI is intentionally used to focus on system logic and OOP design instead of frontend development.

---

## 13. Author

- Name: Nguyen Thi Kim Anh
- Student ID: 2310123
