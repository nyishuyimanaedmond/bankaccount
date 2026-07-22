#include "bankaccount.h"
#include <QDebug>

BankAccount::BankAccount() {
    initDatabase();
}

BankAccount::~BankAccount() {
    if (db.isOpen()) {
        db.close();
    }
}

bool BankAccount::initDatabase() {
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("bank_system.db");

    if (!db.open()) {
        qDebug() << "Error opening database:" << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    QString createTableStr = "CREATE TABLE IF NOT EXISTS accounts ("
                             "account_number INTEGER PRIMARY KEY, "
                             "depositor_name TEXT NOT NULL, "
                             "account_type TEXT NOT NULL, "
                             "balance REAL NOT NULL);";

    return query.exec(createTableStr);
}

bool BankAccount::createAccount(const QString &name, int accNum, const QString &type, double initialBalance) {
    QSqlQuery query;
    query.prepare("INSERT INTO accounts (account_number, depositor_name, account_type, balance) "
                  "VALUES (:accNum, :name, :type, :balance)");
    query.bindValue(":accNum", accNum);
    query.bindValue(":name", name);
    query.bindValue(":type", type);
    query.bindValue(":balance", initialBalance);

    return query.exec();
}

bool BankAccount::searchAccount(int accNum, QString &outName, QString &outType, double &outBalance) {
    QSqlQuery query;
    query.prepare("SELECT depositor_name, account_type, balance FROM accounts WHERE account_number = :accNum");
    query.bindValue(":accNum", accNum);

    if (query.exec() && query.next()) {
        outName = query.value(0).toString();
        outType = query.value(1).toString();
        outBalance = query.value(2).toDouble();
        return true;
    }
    return false;
}

bool BankAccount::deposit(int accNum, double amount) {
    QSqlQuery query;
    query.prepare("UPDATE accounts SET balance = balance + :amount WHERE account_number = :accNum");
    query.bindValue(":amount", amount);
    query.bindValue(":accNum", accNum);
    return query.exec();
}

bool BankAccount::withdraw(int accNum, double amount) {
    double currentBal = getBalance(accNum);
    if (currentBal < amount) return false;

    QSqlQuery query;
    query.prepare("UPDATE accounts SET balance = balance - :amount WHERE account_number = :accNum");
    query.bindValue(":amount", amount);
    query.bindValue(":accNum", accNum);
    return query.exec();
}

double BankAccount::getBalance(int accNum) {
    QSqlQuery query;
    query.prepare("SELECT balance FROM accounts WHERE account_number = :accNum");
    query.bindValue(":accNum", accNum);

    if (query.exec() && query.next()) {
        return query.value(0).toDouble();
    }
    return -1.0;
}

QString BankAccount::getAccountDetails(int accNum) {
    QString name, type;
    double bal;
    if (searchAccount(accNum, name, type, bal)) {
        return QString("Account Holder: %1\nAccount Number: %2\nAccount Type: %3\nCurrent Balance: %4 USD")
        .arg(name, QString::number(accNum), type, QString::number(bal, 'f', 2));
    }
    return "Account Not Found!";
}