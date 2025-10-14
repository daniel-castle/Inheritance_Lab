// Daniel Castillo  MCSCI-272
#ifndef BANK_ACCOUNT_H
#define BANK_ACCOUNT_H

#include <string>

class BankAccount {
private:
    std::string accountNumber;     // unique account id
    std::string accountHolderName; // name of account owner
    double* balance;               // pointer to balance

public:
    // Rule of Three
    BankAccount();
    BankAccount(const std::string& acctNum, const std::string& holder, double initialBalance = 0.0);
    BankAccount(const BankAccount& other);
    BankAccount& operator=(const BankAccount& other);
    virtual ~BankAccount(); //

    // Accessors & Mutator
    std::string getAccountNumber() const;
    std::string getAccountHolderName() const;
    double getBalance() const;
    void setAccountHolderName(const std::string& newName);

    // Core actions
    void deposit(double amount);                // simple helper
    virtual bool withdraw(double amount);       // virtual so derived classes can override

    // Operators (keep same behavior)
    BankAccount& operator+=(double amount);     // deposit if amount > 0
    BankAccount& operator-=(double amount);     // withdraw if 0 < amount <= balance (virtual path)
    bool operator==(const BankAccount& other) const; // same account number
    bool operator<(const BankAccount& other) const;  // compare balance
    bool operator>(const BankAccount& other) const;  // compare balance

    // Static utilities
    static void printAccount(const BankAccount& account);
    static BankAccount createAccountFromInput(); // base helper
protected:
    // small helpers for derived classes
    void addToBalance(double amount);
    bool subtractFromBalance(double amount); // returns false if not enough
};

#endif