#ifndef BANKING_SYSTEM_SIMULATION_CHECKING_ACCOUNT_H
#define BANKING_SYSTEM_SIMULATION_CHECKING_ACCOUNT_H

#include "account.h"

class CheckingAccount : public Account {
 public:
  CheckingAccount(int initial_balance, int max_capacity, bool locked)
      : Account(nextId(), initial_balance),
        max_capacity_(max_capacity),
        locked_(locked) {}

  int getMaxCapacity() const { return max_capacity_; }

  bool isLocked() const { return locked_; }

  void setLocked(bool locked) { locked_ = locked; }

  bool setMaxCapacity(int amount) {
    if (amount < getBalance()) {
      return false;
    }

    max_capacity_ = amount;
    return true;
  }

  bool depositWithCapacityCheck(int amount) {
    if (locked_ || getBalance() + amount > max_capacity_) {
      return false;
    }

    deposit(amount);
    return true;
  }

  bool withdrawUnlocked(int amount) {
    if (locked_) {
      return false;
    }

    return withdraw(amount);
  }

  static int getCount() { return account_count_; }

 private:
  static int nextId() { return 6000 + account_count_++; }

  int max_capacity_;
  bool locked_;
  inline static int account_count_ = 0;
};

#endif
