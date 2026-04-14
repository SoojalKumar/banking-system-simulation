#ifndef BANKING_SYSTEM_SIMULATION_ACCOUNT_H
#define BANKING_SYSTEM_SIMULATION_ACCOUNT_H

#include "id.h"

class Account : public Id {
 public:
  Account(int id, int initial_balance) : Id(id), balance_(initial_balance) {}
  virtual ~Account() = default;

  int getBalance() const { return balance_; }

  void deposit(int amount) { balance_ += amount; }

  bool withdraw(int amount) {
    if (amount > balance_) {
      return false;
    }

    balance_ -= amount;
    return true;
  }

 protected:
  void setBalance(int amount) { balance_ = amount; }

 private:
  int balance_;
};

#endif
