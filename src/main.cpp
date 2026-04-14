#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#include "bank.h"

namespace {

struct ParsedAccountId {
  std::string prefix;
  int number = -1;
};

std::string toUpper(std::string value) {
  std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) {
    return static_cast<char>(std::toupper(ch));
  });
  return value;
}

void printDivider() {
  std::cout << "\n----------------------------------------\n";
}

void printMessage(const std::string& message) {
  std::cout << "[Banking System] " << message << '\n';
}

std::string promptLine(const std::string& message) {
  std::string input;
  while (input.empty()) {
    std::cout << message;
    std::getline(std::cin, input);
  }
  return input;
}

int promptPositiveInteger(const std::string& message, int minimum = 0) {
  while (true) {
    const std::string input = promptLine(message);
    std::stringstream stream(input);
    int value = 0;

    if (stream >> value && stream.eof() && value >= minimum) {
      return value;
    }

    printMessage("Please enter a valid number.");
  }
}

char promptMenuChoice(const std::vector<std::string>& items) {
  for (const auto& item : items) {
    std::cout << "  " << item << '\n';
  }

  std::string input = promptLine("Select an option: ");
  return static_cast<char>(std::toupper(static_cast<unsigned char>(input.front())));
}

ParsedAccountId parseAccountId(const std::string& raw_value) {
  ParsedAccountId parsed;
  if (raw_value.size() < 4) {
    return parsed;
  }

  parsed.prefix = toUpper(raw_value.substr(0, 3));
  try {
    parsed.number = std::stoi(raw_value.substr(3));
  } catch (...) {
    parsed.number = -1;
  }

  return parsed;
}

void printBankSummary(const Bank& bank) {
  printDivider();
  printMessage("Bank name: " + bank.getName());
  printMessage("Address: " + bank.getAddress());
  printMessage("Working hours: " + bank.getWorkingHours());
  printMessage("Total balance across all accounts: $" +
               std::to_string(bank.getAggregateBalance()));
  printMessage("Total bank accounts: " +
               std::to_string(bank.getBankAccounts().size()));
}

void printDetailedBankAccount(const BankAccount& account) {
  printDivider();
  printMessage("Bank account: BNK" + std::to_string(account.getId()));
  printMessage("Account holder: " + account.getFullName());
  printMessage("SSN: " + account.getSsn());
  printMessage("Sub-account count: " +
               std::to_string(account.getSubAccountCount()));
  printMessage("Aggregate balance: $" +
               std::to_string(account.getAggregateBalance()));

  for (const auto& savings : account.getSavingsAccounts()) {
    std::cout << "  SAV" << savings.getId() << " | Savings | Balance: $"
              << savings.getBalance() << '\n';
  }

  for (const auto& checking : account.getCheckingAccounts()) {
    std::cout << "  CHK" << checking.getId() << " | Checking | Balance: $"
              << checking.getBalance() << " | Max Capacity: $"
              << checking.getMaxCapacity() << " | "
              << (checking.isLocked() ? "Locked" : "Unlocked") << '\n';
  }
}

void handleSavingsAccount(SavingsAccount& account) {
  while (true) {
    printDivider();
    printMessage("Managing savings account SAV" + std::to_string(account.getId()));
    const char choice = promptMenuChoice({
        "D - Deposit funds",
        "W - Withdraw funds",
        "V - View balance",
        "X - Return to previous menu",
    });

    if (choice == 'X') {
      return;
    }

    if (choice == 'V') {
      printMessage("Current balance: $" + std::to_string(account.getBalance()));
      continue;
    }

    const int amount = promptPositiveInteger("Enter amount: ", 1);
    if (choice == 'D') {
      account.deposit(amount);
      printMessage("Deposit completed. New balance: $" +
                   std::to_string(account.getBalance()));
    } else if (choice == 'W') {
      if (account.withdraw(amount)) {
        printMessage("Withdrawal completed. New balance: $" +
                     std::to_string(account.getBalance()));
      } else {
        printMessage("Withdrawal failed because the balance is too low.");
      }
    }
  }
}

void handleCheckingAccount(CheckingAccount& account) {
  while (true) {
    printDivider();
    printMessage("Managing checking account CHK" +
                 std::to_string(account.getId()));
    const char choice = promptMenuChoice({
        "D - Deposit funds",
        "W - Withdraw funds",
        "C - Change maximum capacity",
        "L - Lock account",
        "U - Unlock account",
        "V - View account details",
        "X - Return to previous menu",
    });

    if (choice == 'X') {
      return;
    }

    if (choice == 'V') {
      printMessage("Balance: $" + std::to_string(account.getBalance()));
      printMessage("Maximum capacity: $" +
                   std::to_string(account.getMaxCapacity()));
      printMessage(std::string("Status: ") +
                   (account.isLocked() ? "Locked" : "Unlocked"));
      continue;
    }

    if (choice == 'L') {
      account.setLocked(true);
      printMessage("Checking account locked.");
      continue;
    }

    if (choice == 'U') {
      account.setLocked(false);
      printMessage("Checking account unlocked.");
      continue;
    }

    if (choice == 'C') {
      const int capacity = promptPositiveInteger("Enter new maximum capacity: ");
      if (account.setMaxCapacity(capacity)) {
        printMessage("Maximum capacity updated.");
      } else {
        printMessage("Capacity must be at least the current balance.");
      }
      continue;
    }

    const int amount = promptPositiveInteger("Enter amount: ", 1);
    if (choice == 'D') {
      if (account.depositWithCapacityCheck(amount)) {
        printMessage("Deposit completed. New balance: $" +
                     std::to_string(account.getBalance()));
      } else {
        printMessage(
            "Deposit failed because the account is locked or exceeds capacity.");
      }
    } else if (choice == 'W') {
      if (account.withdrawUnlocked(amount)) {
        printMessage("Withdrawal completed. New balance: $" +
                     std::to_string(account.getBalance()));
      } else {
        printMessage(
            "Withdrawal failed because the account is locked or balance is low.");
      }
    }
  }
}

void handleBankAccount(BankAccount& account) {
  while (true) {
    printDivider();
    printMessage("Managing bank account BNK" + std::to_string(account.getId()));
    const char choice = promptMenuChoice({
        "S - Open savings sub-account",
        "C - Open checking sub-account",
        "M - Manage an existing sub-account",
        "E - Close a sub-account",
        "D - View detailed account information",
        "B - View brief account summary",
        "X - Return to previous menu",
    });

    if (choice == 'X') {
      return;
    }

    if (choice == 'S') {
      const int opening_balance =
          promptPositiveInteger("Enter initial balance for savings account: ");
      SavingsAccount& savings = account.createSavingsAccount(opening_balance);
      printMessage("Created savings account SAV" + std::to_string(savings.getId()));
      continue;
    }

    if (choice == 'C') {
      const int opening_balance =
          promptPositiveInteger("Enter initial balance for checking account: ");
      const int max_capacity = promptPositiveInteger(
          "Enter maximum capacity for checking account: ", opening_balance);
      const std::string lock_input =
          promptLine("Start account locked? (y/N): ");
      const bool locked =
          !lock_input.empty() &&
          std::toupper(static_cast<unsigned char>(lock_input.front())) == 'Y';

      CheckingAccount& checking = account.createCheckingAccount(
          opening_balance, max_capacity, locked);
      printMessage("Created checking account CHK" +
                   std::to_string(checking.getId()));
      continue;
    }

    if (choice == 'D') {
      printDetailedBankAccount(account);
      continue;
    }

    if (choice == 'B') {
      printMessage("Account BNK" + std::to_string(account.getId()) +
                   " | Holder: " + account.getFullName() +
                   " | Sub-accounts: " +
                   std::to_string(account.getSubAccountCount()) +
                   " | Aggregate balance: $" +
                   std::to_string(account.getAggregateBalance()));
      continue;
    }

    const ParsedAccountId parsed =
        parseAccountId(promptLine("Enter sub-account id (SAV#### or CHK####): "));

    if (choice == 'M') {
      if (parsed.prefix == "SAV") {
        if (SavingsAccount* savings = account.findSavingsAccount(parsed.number)) {
          handleSavingsAccount(*savings);
        } else {
          printMessage("Savings account not found.");
        }
      } else if (parsed.prefix == "CHK") {
        if (CheckingAccount* checking =
                account.findCheckingAccount(parsed.number)) {
          handleCheckingAccount(*checking);
        } else {
          printMessage("Checking account not found.");
        }
      } else {
        printMessage("Invalid sub-account id format.");
      }
      continue;
    }

    if (choice == 'E') {
      bool removed = false;
      if (parsed.prefix == "SAV") {
        removed = account.closeSavingsAccount(parsed.number);
      } else if (parsed.prefix == "CHK") {
        removed = account.closeCheckingAccount(parsed.number);
      }

      printMessage(removed ? "Sub-account closed successfully."
                           : "Sub-account not found.");
    }
  }
}

Bank initializeBank() {
  printDivider();
  printMessage("Set up your bank before starting the simulation.");
  const std::string name = promptLine("Bank name: ");
  const std::string address = promptLine("Bank address: ");
  const std::string working_hours = promptLine("Working hours: ");
  return Bank(name, address, working_hours);
}

}  // namespace

int main() {
  Bank bank = initializeBank();

  while (true) {
    printBankSummary(bank);
    const char choice = promptMenuChoice({
        "A - Show number of bank accounts",
        "S - Show number of savings accounts",
        "H - Show number of checking accounts",
        "O - Open a new bank account",
        "C - Close a bank account",
        "M - Manage a bank account",
        "D - View detailed bank information",
        "B - View brief bank summary",
        "X - Exit application",
    });

    if (choice == 'X') {
      printMessage("Thank you for using the Banking System Simulation.");
      break;
    }

    if (choice == 'A') {
      printMessage("Total bank accounts: " +
                   std::to_string(BankAccount::getCount()));
      continue;
    }

    if (choice == 'S') {
      printMessage("Total savings accounts: " +
                   std::to_string(SavingsAccount::getCount()));
      continue;
    }

    if (choice == 'H') {
      printMessage("Total checking accounts: " +
                   std::to_string(CheckingAccount::getCount()));
      continue;
    }

    if (choice == 'O') {
      const std::string first_name = promptLine("Account holder first name: ");
      const std::string last_name = promptLine("Account holder last name: ");
      const std::string ssn = promptLine("Account holder SSN: ");
      BankAccount& account =
          bank.createBankAccount(first_name, last_name, ssn);
      printMessage("Created bank account BNK" + std::to_string(account.getId()));
      handleBankAccount(account);
      continue;
    }

    if (choice == 'D') {
      printBankSummary(bank);
      for (const auto& account : bank.getBankAccounts()) {
        printDetailedBankAccount(account);
      }
      continue;
    }

    if (choice == 'B') {
      printBankSummary(bank);
      for (const auto& account : bank.getBankAccounts()) {
        printMessage("BNK" + std::to_string(account.getId()) + " | Holder: " +
                     account.getFullName() + " | Aggregate balance: $" +
                     std::to_string(account.getAggregateBalance()));
      }
      continue;
    }

    const ParsedAccountId parsed =
        parseAccountId(promptLine("Enter bank account id (BNK#####): "));
    if (parsed.prefix != "BNK") {
      printMessage("Invalid bank account id format.");
      continue;
    }

    if (choice == 'M') {
      if (BankAccount* account = bank.findBankAccount(parsed.number)) {
        handleBankAccount(*account);
      } else {
        printMessage("Bank account not found.");
      }
      continue;
    }

    if (choice == 'C') {
      const bool removed = bank.closeBankAccount(parsed.number);
      printMessage(removed ? "Bank account closed successfully."
                           : "Bank account not found.");
    }
  }

  return 0;
}
