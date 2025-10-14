// Daniel Castillo  MCSCI-272
#include "CheckingAccount.h"
#include <iostream>
using namespace std;

CheckingAccount::CheckingAccount(const string& acctNum, const string& holder, double initialBalance, double fee)
: BankAccount(acctNum, holder, initialBalance), transactionFee(fee < 0.0 ? 0.0 : fee) {}

bool CheckingAccount::withdraw(double amount) {
    if (amount <= 0.0) {
        cout << "[Error] Withdrawal must be positive.\n";
        return false;
    }
    double total = amount + transactionFee;
    if (getBalance() < total) {
        cout << "[Error] Insufficient funds (need $" << total << ").\n";
        return false;
    }
    // first withdraw the amount using base logic
    if (!BankAccount::withdraw(amount)) return false;

    // subtractFromBalance returns false only if not enough (already checked)

    if (!subtractFromBalance(transactionFee)) return false;
    return true;
}