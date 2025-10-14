// Daniel Castillo  MCSCI-272
#include "SavingsAccount.h"
#include <iostream>
using namespace std;

SavingsAccount::SavingsAccount(const string& acctNum, const string& holder, double initialBalance, double ratePercent)
    : BankAccount(acctNum, holder, initialBalance) {
    // checks ratePercent to ensure value not negative
    if (ratePercent < 0) {
        interestRate = 0.0;
    }
    else {
        interestRate = ratePercent;
    }
}

void SavingsAccount::calculateInterest() {
    double add = getBalance() * (interestRate / 100.0);

    if (add > 0.0) {
        *this += add; // reuse deposit operator
        cout << "[Completed] Interest added: $" << add << endl;

    } else {
        cout << "[Info] No interest added.\n";
    }
}