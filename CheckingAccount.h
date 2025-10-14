// Daniel Castillo  MCSCI-272
#ifndef CHECKING_ACCOUNT_H
#define CHECKING_ACCOUNT_H

#include "BankAccount.h"

class CheckingAccount : public BankAccount {
private:
    double transactionFee; // fee charged on each withdrawal

public:
    CheckingAccount(const std::string& acctNum, const std::string& holder, double initialBalance, double fee);
    bool withdraw(double amount) override; // apply fee
};

#endif