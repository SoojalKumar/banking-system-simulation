#ifndef BANKING_SYSTEM_SIMULATION_BANK_ACCOUNT_H
#define BANKING_SYSTEM_SIMULATION_BANK_ACCOUNT_H

#include <string>
#include <vector>

#include "checking_account.h"
#include "id.h"
#include "savings_account.h"

class BankAccount : public Id {
 public:
  BankAccount(const std::string& first_name,
              const std::string& last_name,
              const std::string& ssn)
      : Id(nextId()),
        full_name_(first_name + " " + last_name),
        ssn_(ssn) {}

  const std::string& getFullName() const { return full_name_; }

  const std::string& getSsn() const { return ssn_; }

  SavingsAccount& createSavingsAccount(int initial_balance) {
    savings_accounts_.emplace_back(initial_balance);
    return savings_accounts_.back();
  }

  CheckingAccount& createCheckingAccount(int initial_balance,
                                         int max_capacity,
                                         bool locked) {
    checking_accounts_.emplace_back(initial_balance, max_capacity, locked);
    return checking_accounts_.back();
  }

  SavingsAccount* findSavingsAccount(int id) {
    for (auto& account : savings_accounts_) {
      if (account.getId() == id) {
        return &account;
      }
    }
    return nullptr;
  }

  CheckingAccount* findCheckingAccount(int id) {
    for (auto& account : checking_accounts_) {
      if (account.getId() == id) {
        return &account;
      }
    }
    return nullptr;
  }

  bool closeSavingsAccount(int id) {
    for (auto it = savings_accounts_.begin(); it != savings_accounts_.end();
         ++it) {
      if (it->getId() == id) {
        savings_accounts_.erase(it);
        return true;
      }
    }
    return false;
  }

  bool closeCheckingAccount(int id) {
    for (auto it = checking_accounts_.begin(); it != checking_accounts_.end();
         ++it) {
      if (it->getId() == id) {
        checking_accounts_.erase(it);
        return true;
      }
    }
    return false;
  }

  int getSubAccountCount() const {
    return static_cast<int>(savings_accounts_.size() + checking_accounts_.size());
  }

  int getAggregateBalance() const {
    int total = 0;

    for (const auto& account : savings_accounts_) {
      total += account.getBalance();
    }

    for (const auto& account : checking_accounts_) {
      total += account.getBalance();
    }

    return total;
  }

  const std::vector<SavingsAccount>& getSavingsAccounts() const {
    return savings_accounts_;
  }

  const std::vector<CheckingAccount>& getCheckingAccounts() const {
    return checking_accounts_;
  }

  static int getCount() { return account_count_; }

 private:
  static int nextId() { return 10000 + account_count_++; }

  std::string full_name_;
  std::string ssn_;
  std::vector<SavingsAccount> savings_accounts_;
  std::vector<CheckingAccount> checking_accounts_;
  inline static int account_count_ = 0;
};

#endif
