# Multi-Account Banking System (C++)

**Tools:** C++, Object-Oriented Programming (Inheritance & Polymorphism), STL (`std::vector`), File I/O

## Overview
A collaborative, menu-driven C++ banking application built using object-oriented inheritance. The system manages polymorphic Checking and Savings accounts (`vector<Account*>`), supporting account creation, deposits, withdrawals, inter-account transfers, account listing, and persistent file storage.

## System Architecture
- **Base Class (`Account`):** Defines core account attributes, virtual methods, and shared account operations.
- **Derived Classes (`AccountChecking` & `AccountSavings`):** Extend the base `Account` class with specialized rules including `transactionFee` for checking accounts and `minimumBalance` enforcement for savings accounts.
- **Account Management & Persistence:** Stores polymorphic account pointers dynamically and handles file loading/saving across sessions.

## My Contributions
- **Base `Account` Class (`Account.h`, `Account.cpp`):** Updated and refactored the foundational `Account` class to support polymorphic checking and savings subclasses cleanly.
- **Debugging & Code Conformity:** Conducted end-to-end debugging, edge-case testing, and style/conformity verification across team modules.
- **Documentation:** Authored pseudocode and technical documentation detailing program flow and class interactions.

## Supported Operations
1. Add a new account (Checking or Savings)
2. Deposit funds into an account
3. Withdraw funds from an account
4. Transfer funds between accounts
5. Print a formatted list of all active accounts
6. Save and exit the transaction

- **Documentation:** View the full system design and pseudocode in [`docs/Design-Document.pdf`](./docs/Design-Document.pdf).
