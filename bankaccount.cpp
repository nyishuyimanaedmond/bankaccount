#include "bankaccount.h"

BankAccount::BankAccount() {
    depositorName = "";
    accountNumber = 0;
    accountType = "Savings";
    balance = 0.0;
}

BankAccount::BankAccount(QString name, int accNum, QString type, double initialBalance) {
    createAccount(name, accNum, type, initialBalance);
}

void BankAccount::createAccount(QString name, int accNum, QString type, double initialBalance) {
    depositorName = name;
    accountNumber = accNum;
    accountType = type;
    balance = (initialBalance >= 0) ? initialBalance : 0.0;
}

bool BankAccount::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        return true;
    }
    return false;
}

bool BankAccount::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        return true;
    }
    return false;
}

QString BankAccount::getDepositorName() const { return depositorName; }
int BankAccount::getAccountNumber() const { return accountNumber; }
QString BankAccount::getAccountType() const { return accountType; }
double BankAccount::getBalance() const { return balance; }

QString BankAccount::getBalanceString() const {
    return QString("$%1").arg(balance, 0, 'f', 2);
}

QString BankAccount::getAccountDetails() const {
    return QString("==================== BANK ACCOUNT DETAILS ====================\n"
                   "Account Holder : %1\n"
                   "Account Number : %2\n"
                   "Account Type   : %3\n"
                   "Current Balance: %4\n"
                   "Status         : Active\n"
                   "============================================================")
        .arg(depositorName)
        .arg(accountNumber)
        .arg(accountType)
        .arg(getBalanceString());
}