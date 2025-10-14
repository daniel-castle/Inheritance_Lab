// Daniel Castillo  MCSCI-272
#ifndef SAVINGS_ACCOUNT_H
#define SAVINGS_ACCOUNT_H

#include "BankAccount.h"

class SavingsAccount : public BankAccount {
private:
    double interestRate; // ex: 2.5 = 2.5%

public:
    SavingsAccount(const std::string& acctNum, const std::string& holder, double initialBalance, double ratePercent);
    void calculateInterest(); // adds (balance * rate/100) to balance
};

#endif