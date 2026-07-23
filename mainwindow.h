#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include <QStatusBar>
#include <QList>
#include "bankaccount.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCreateAccount();
    void onSearchAccount();
    void onDeposit();
    void onWithdraw();
    void onCheckBalance();
    void onDisplayDetails();
    void onReset();
    void onExit();
    void onTableAccountSelected(int row, int column);

private:
    void setupUI();
    void applyStylesheet();
    BankAccount* findAccount(int accNum);
    void updateDashboard(const BankAccount &acc);
    void refreshTable(const QList<BankAccount> &accountsToDisplay);

    QList<BankAccount> database;
    BankAccount *currentAccount;

    QLineEdit *searchInput;
    QLineEdit *amountInput;

    QLabel *lblHolderVal;
    QLabel *lblAccNumVal;
    QLabel *lblTypeVal;
    QLabel *lblBalanceVal;

    QTableWidget *accountsTable;
};

#endif // MAINWINDOW_H