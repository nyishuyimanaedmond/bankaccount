#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include "bankaccount.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    void showInDetailsBox(const QString &text);

private slots:
    void onCreateAccount();
    void onSearchAccount();
    void onDeposit();
    void onWithdraw();
    void onCheckBalance();
    void onDisplayDetails();
    void onReset();
    void onExit();

private:
    Ui::MainWindow *ui;
    BankAccount account;
    QTextEdit *detailsDisplay; // Display nshya izajya yakira amakuru
};

#endif // MAINWINDOW_H