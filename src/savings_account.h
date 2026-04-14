#ifndef BANKING_SYSTEM_SIMULATION_SAVINGS_ACCOUNT_H
#define BANKING_SYSTEM_SIMULATION_SAVINGS_ACCOUNT_H

#include "account.h"

class SavingsAccount : public Account {
 public:
  explicit SavingsAccount(int initial_balance)
      : Account(nextId(), initial_balance) {}

  static int getCount() { return account_count_; }

 private:
  static int nextId() { return 1000 + account_count_++; }

  inline static int account_count_ = 0;
};

#endif
