#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <QString>
#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>

class BankAccount {
private:
    QSqlDatabase db;

public:
    BankAccount();
    ~BankAccount();

    bool initDatabase();
    bool createAccount(const QString &name, int accNum, const QString &type, double initialBalance);
    bool searchAccount(int accNum, QString &outName, QString &outType, double &outBalance);
    bool deposit(int accNum, double amount);
    bool withdraw(int accNum, double amount);
    double getBalance(int accNum);
    QString getAccountDetails(int accNum);
};

#endif // BANKACCOUNT_H