# Banking System Simulation

A portfolio-ready C++ console application that simulates core banking workflows such as opening bank accounts, creating savings and checking sub-accounts, depositing funds, withdrawing funds, locking checking accounts, and viewing account summaries.

## Description

This project was built as a banking system assignment and then refactored into a cleaner, more professional codebase. The application models a bank that can manage multiple customer bank accounts, each of which can contain savings and checking sub-accounts. The interface is menu-driven and designed for interactive command-line use.

## Features

- Create and manage customer bank accounts
- Open savings accounts
- Open checking accounts with configurable maximum capacity
- Deposit and withdraw funds
- Lock and unlock checking accounts
- View brief and detailed account summaries
- Track aggregate balances across the bank

## Tech Stack

- C++
- Standard Library
- `clang++` or another C++17-compatible compiler
- Makefile for build automation

## Project Structure

```text
.
├── docs/
│   └── project-notes.md
├── src/
│   ├── account.h
│   ├── bank.h
│   ├── bank_account.h
│   ├── checking_account.h
│   ├── id.h
│   ├── main.cpp
│   └── savings_account.h
├── tests/
│   └── manual-test-plan.md
├── .gitignore
├── Makefile
└── README.md
```

## How To Run

Build the project:

```bash
make
```

Run the application:

```bash
./banking-system-simulation
```

Or build and run in one flow:

```bash
make run
```

## Example Usage

Typical flow inside the application:

1. Enter the bank name, address, and working hours.
2. Open a new bank account.
3. Create a savings or checking sub-account.
4. Deposit or withdraw funds.
5. Review brief or detailed account information.

Sample session:

```text
Bank name: Demo Bank
Bank address: San Jose, CA
Working hours: 9 AM - 5 PM
Select an option: O
Account holder first name: Soojal
Account holder last name: Kumar
Account holder SSN: 123-45-6789
```

## Future Improvements

- Persist account data to files or a database
- Add interest calculation for savings accounts
- Introduce transaction history and audit logs
- Add automated unit tests
- Improve authentication and input validation

