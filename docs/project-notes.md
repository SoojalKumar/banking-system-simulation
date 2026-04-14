# Project Notes

## Overview

This project simulates a simple banking system with support for:

- Bank-level account management
- Savings accounts
- Checking accounts
- Deposits and withdrawals
- Aggregate balance reporting

## Refactoring Summary

The original submission included platform-specific console code, generated cache files, and duplicated menu logic. The refactored version focuses on:

- portable C++17 code
- clearer file and type names
- safer account operations
- simpler menus and prompts
- cleaner repository organization for portfolio presentation

## Design Notes

- `Bank` manages customer bank accounts.
- `BankAccount` manages savings and checking sub-accounts.
- `SavingsAccount` and `CheckingAccount` both inherit from a shared `Account` base class.
- `CheckingAccount` supports lock/unlock behavior and a maximum capacity rule.

