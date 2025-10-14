// Daniel Castillo  MCSCI-272
#include <iostream>
#include <string>
#include <vector>
#include <limits>
#include <memory>
#include "BankAccount.h"
#include "CheckingAccount.h"
#include "SavingsAccount.h"

using namespace std;

void ClearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int Menu() {
    int choice;

    cout << "\nBank Account Manager\n";
    cout << "1. Create Checking account\n";
    cout << "2. Create Savings account\n";
    cout << "3. List accounts\n";
    cout << "4. Show account\n";
    cout << "5. Deposit\n";
    cout << "6. Withdraw\n";
    cout << "7. Apply interest (Savings only)\n";
    cout << "8. Compare two accounts\n";
    cout << "9. Quit\n";
    cout << "Enter your choice: ";

    while (!(cin >> choice) || choice < 1 || choice > 10) {
        cout << "Invalid choice. Enter 1-10: ";
        ClearBadInput();
    }
    ClearBadInput();
    return choice;
}

int FindAccountIndex(const vector<unique_ptr<BankAccount>>& v, const string& acctNum) {
    for (int i = 0; i < (int)v.size(); ++i)
        if (v[i]->getAccountNumber() == acctNum)
            return i;
    return -1;
}

void ActionCreateChecking(vector<unique_ptr<BankAccount>>& accounts) {
    string acct, name;
    double initial, fee;

    cout << "Enter new account number: ";
    getline(cin, acct);
    cout << "Enter account holder name: ";
    getline(cin, name);

    cout << "Enter initial balance (>= 0): ";
    if (!(cin >> initial) || initial < 0.0) {
        cout << "[Error] Invalid amount. Using $0.00.\n"; initial = 0.0;
    }
    ClearBadInput();

    cout << "Enter per-transaction fee (>= 0): ";
    if (!(cin >> fee) || fee < 0.0) {
        cout << "[Error] Invalid fee. Using $0.00.\n"; fee = 0.0;
    }
    ClearBadInput();

    if (FindAccountIndex(accounts, acct) != -1) {
        cout << "[Error] Account number already exists.\n"; return;
    }

    accounts.push_back(make_unique<CheckingAccount>(acct, name, initial, fee));
    cout << "[Complete] Checking account created.\n";
}

void ActionCreateSavings(vector<unique_ptr<BankAccount>>& accounts) {
    string acct, name;
    double initial, rate;

    cout << "Enter new account number: ";
    getline(cin, acct);
    cout << "Enter account holder name: ";
    getline(cin, name);

    // initial input checker
    cout << "Enter initial balance (>= 0): ";
    if (!(cin >> initial) || initial < 0.0) {
        cout << "[Error] Invalid amount. Using $0.00.\n"; initial = 0.0;
    }
    ClearBadInput();

    // rate input checker
    cout << "Enter interest rate (%) (>= 0): ";
    if (!(cin >> rate) || rate < 0.0) {
        cout << "[Error] Invalid rate. Using 0%.\n"; rate = 0.0;
    }
    ClearBadInput();

    if (FindAccountIndex(accounts, acct) != -1) {
        cout << "[Error] Account number already exists.\n"; return;
    }

    accounts.push_back(make_unique<SavingsAccount>(acct, name, initial, rate));
    cout << "[Complete] Savings account created.\n";
}

void ActionList(const vector<unique_ptr<BankAccount>>& accounts) {
    if (accounts.empty()) {
        cout << "(No accounts)\n"; return;
    }
    for (const auto& p : accounts) BankAccount::printAccount(*p);
}

void ActionShow(const vector<unique_ptr<BankAccount>>& accounts) {
    string acct;
    cout << "Enter account number: ";
    getline(cin, acct);
    int index = FindAccountIndex(accounts, acct);
    if (index == -1) {
        cout << "[Error] Not found.\n"; return;
    }
    BankAccount::printAccount(*accounts[index]);
}

void ActionDeposit(vector<unique_ptr<BankAccount>>& accounts) {
    string acct;
    cout << "Enter account number: ";
    getline(cin, acct);
    int index = FindAccountIndex(accounts, acct);
    if (index == -1) { cout << "[Error] Not found.\n"; return; }

    double amount;
    cout << "Enter deposit amount: ";
    if (!(cin >> amount)) { cout << "[Error] Invalid amount.\n"; ClearBadInput(); return; }
    ClearBadInput();

    *accounts[index] += amount; // operator+= still works
    cout << "Balance: $" << accounts[index]->getBalance() << '\n';
}

void ActionWithdraw(vector<unique_ptr<BankAccount>>& accounts) {
    string acct;
    cout << "Enter account number: ";
    getline(cin, acct);
    int index = FindAccountIndex(accounts, acct);
    if (index == -1) { cout << "[Error] Not found.\n"; return; }

    double amount;
    cout << "Enter withdrawal amount: ";
    if (!(cin >> amount)) { cout << "[Error] Invalid amount.\n"; ClearBadInput(); return; }
    ClearBadInput();

    if (accounts[index]->withdraw(amount)) {
        cout << "Balance: $" << accounts[index]->getBalance() << '\n';
    }
}

void ActionApplyInterest(vector<unique_ptr<BankAccount>>& accounts) {
    string acct;
    cout << "Enter savings account number: ";
    getline(cin, acct);
    int index = FindAccountIndex(accounts, acct);
    if (index == -1) { cout << "[Error] Not found.\n"; return; }

    // try to use as SavingsAccount
    if (auto* sav = dynamic_cast<SavingsAccount*>(accounts[index].get())) {
        sav->calculateInterest();
        cout << "Balance: $" << sav->getBalance() << '\n';
    } else {
        cout << "[Error] That account is not a SavingsAccount.\n";
    }
}

void ActionCompare(const vector<unique_ptr<BankAccount>>& accounts) {
    if (accounts.size() < 2) {
        cout << "[Error] You need at least two accounts to compare.\n";
        return;
    }

    string acct1, acct2;
    cout << "Enter the first account number: ";
    getline(cin, acct1);
    cout << "Enter the second account number: ";
    getline(cin, acct2);

    int i1 = FindAccountIndex(accounts, acct1);
    int i2 = FindAccountIndex(accounts, acct2);
    if (i1 == -1 || i2 == -1) { cout << "[Error] One or both of those accounts were not found.\n"; return; }

    const BankAccount& A = *accounts[i1];
    const BankAccount& B = *accounts[i2];

    cout << "\n=== Account Comparison ===\n";
    cout << "Comparing Account #" << A.getAccountNumber() << " and Account #" << B.getAccountNumber() << "...\n";

    if (A == B) {
        cout << " Both accounts have the same account number.\n";
    } else {
        cout << " The accounts have different account numbers.\n";
    }

    if (A.getBalance() == B.getBalance()) {
        cout << " Both accounts have the same balance.\n";
    } else if (A < B) {
        cout << " Account #" << A.getAccountNumber() << " has a smaller balance than Account #" << B.getAccountNumber() << ".\n";
    } else {
        cout << " Account #" << A.getAccountNumber() << " has a larger balance than Account #" << B.getAccountNumber() << ".\n";
    }
    cout << "===========================\n";
}



int MenuChoiceLoop() {
    int choice;
    do {
        choice = Menu();
        // 1-10 accepted in Menu()
        return choice;
    } while (true);
}

int main() {
    vector<unique_ptr<BankAccount>> accounts;
    int choice;

    do {
        choice = MenuChoiceLoop();
        switch (choice) {
            case 1: ActionCreateChecking(accounts); break;
            case 2: ActionCreateSavings(accounts); break;
            case 3: ActionList(accounts); break;
            case 4: ActionShow(accounts); break;
            case 5: ActionDeposit(accounts); break;
            case 6: ActionWithdraw(accounts); break;
            case 7: ActionApplyInterest(accounts); break;    // Savings only
            case 8: ActionCompare(accounts); break;
            case 9: cout << "Exiting program.\n"; break;
        }
    } while (choice != 9);

    return 0;
}