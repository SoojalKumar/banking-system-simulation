#ifndef BANKING_SYSTEM_SIMULATION_BANK_H
#define BANKING_SYSTEM_SIMULATION_BANK_H

#include <string>
#include <vector>

#include "bank_account.h"

class Bank {
 public:
  Bank(const std::string& name,
       const std::string& address,
       const std::string& working_hours)
      : name_(name), address_(address), working_hours_(working_hours) {}

  const std::string& getName() const { return name_; }
  const std::string& getAddress() const { return address_; }
  const std::string& getWorkingHours() const { return working_hours_; }

  BankAccount& createBankAccount(const std::string& first_name,
                                 const std::string& last_name,
                                 const std::string& ssn) {
    bank_accounts_.emplace_back(first_name, last_name, ssn);
    return bank_accounts_.back();
  }

  BankAccount* findBankAccount(int id) {
    for (auto& account : bank_accounts_) {
      if (account.getId() == id) {
        return &account;
      }
    }
    return nullptr;
  }

  bool closeBankAccount(int id) {
    for (auto it = bank_accounts_.begin(); it != bank_accounts_.end(); ++it) {
      if (it->getId() == id) {
        bank_accounts_.erase(it);
        return true;
      }
    }
    return false;
  }

  int getAggregateBalance() const {
    int total = 0;
    for (const auto& account : bank_accounts_) {
      total += account.getAggregateBalance();
    }
    return total;
  }

  const std::vector<BankAccount>& getBankAccounts() const {
    return bank_accounts_;
  }

 private:
  std::string name_;
  std::string address_;
  std::string working_hours_;
  std::vector<BankAccount> bank_accounts_;
};

#endif
