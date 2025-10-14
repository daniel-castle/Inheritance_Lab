// Daniel Castillo  MCSCI-272
#include "BankAccount.h"
#include <iostream>
#include <limits>
using namespace std;

// Rule of Three

BankAccount::BankAccount() : accountNumber(""), accountHolderName(""), balance(new double(0.0)) {}

BankAccount::BankAccount(const string& acctNum, const string& holder, double initialBalance) : accountNumber(acctNum)
                        , accountHolderName(holder), balance(new double(0.0)) {

    if (initialBalance < 0.0) {
        cout << "[Error] Initial balance cannot be negative.\n";
        *balance = 0.0;
    } else {
        *balance = initialBalance;
    }
}

BankAccount::BankAccount(const BankAccount& other) : accountNumber(other.accountNumber),
                        accountHolderName(other.accountHolderName), balance(new double(*other.balance)) {}

BankAccount& BankAccount::operator=(const BankAccount& other) {
    if (this != &other) {
        accountNumber = other.accountNumber;
        accountHolderName = other.accountHolderName;
        *balance = *other.balance;
    }
    return *this;
}

BankAccount::~BankAccount() {
    delete balance;
    balance = nullptr;
}

// Accessors / Mutator
string BankAccount::getAccountNumber() const { return accountNumber; }
string BankAccount::getAccountHolderName() const { return accountHolderName; }
double BankAccount::getBalance() const { return *balance; }

void BankAccount::setAccountHolderName(const string& newName) {
    if (newName.empty()) {
        cout << "[Error] Name cannot be empty.\n";
        return;
    }
    accountHolderName = newName;
}

// Protected helpers
void BankAccount::addToBalance(double amount) { *balance += amount; }

bool BankAccount::subtractFromBalance(double amount) {
    if (amount > *balance) return false;
    *balance -= amount;
    return true;
}

// Core actions
void BankAccount::deposit(double amount) {
    *this += amount; // reuse operator+=
}

bool BankAccount::withdraw(double amount) {
    if (amount <= 0.0) {
        cout << "[Error] Withdrawal must be positive.\n";
        return false;
    }
    if (!subtractFromBalance(amount)) {
        cout << "[Error] Insufficient funds.\n";
        return false;
    }
    return true;
}

// Operator Overloads
BankAccount& BankAccount::operator+=(double amount) {
    if (amount <= 0.0) {
        cout << "[Error] Deposit must be positive.\n";
        return *this;
    }
    addToBalance(amount);
    return *this;
}

BankAccount& BankAccount::operator-=(double amount) {
    withdraw(amount);
    return *this;
}

// Comparisons
bool BankAccount::operator==(const BankAccount& other) const {
    return accountNumber == other.accountNumber;
}
bool BankAccount::operator<(const BankAccount& other) const {
    return *balance < *other.balance;
}
bool BankAccount::operator>(const BankAccount& other) const {
    return *balance > *other.balance;
}

// Static utilities
void BankAccount::printAccount(const BankAccount& a) {
    cout << "====================\n";
    cout << "Account #: " << a.accountNumber << '\n';
    cout << "Holder  : " << a.accountHolderName << '\n';
    cout << "Balance : $" << a.getBalance() << '\n';
    cout << "====================\n";
}

BankAccount BankAccount::createAccountFromInput() {
    string acct, name;
    double initial = 0.0;

    cout << "Enter new account number: ";
    getline(cin, acct);

    cout << "Enter account holder name: ";
    getline(cin, name);

    cout << "Enter initial balance (>= 0): ";
    if (!(cin >> initial)) {
        cout << "[Error] Invalid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        initial = 0.0;
    } else if (initial < 0.0) {
        cout << "[Error] Initial balance cannot be negative.\n";
        initial = 0.0;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return BankAccount(acct, name, initial);
}