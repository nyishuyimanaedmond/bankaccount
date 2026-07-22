#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 1. Kura burundu "Fermer"
    for (QWidget *widget : this->findChildren<QWidget*>()) {
        if (widget->objectName().toLower().contains("fermer") ||
            widget->property("text").toString().toLower().contains("fermer")) {
            widget->hide();
            widget->deleteLater();
        }
    }

    // 2. Remera uburyo bwo kwandika muri Account Details
    detailsDisplay = new QTextEdit(this);
    detailsDisplay->setReadOnly(true); // Kugira ngo umuntu atayisiba n'intoki

    // Shakisha QGroupBox yitwa "Account Details" uyishyiremo QTextEdit nshya
    QGroupBox *detailsGroup = nullptr;
    for (QGroupBox *box : ui->centralwidget->findChildren<QGroupBox*>()) {
        if (box->title().toLower().contains("detail")) {
            detailsGroup = box;
            break;
        }
    }

    if (detailsGroup) {
        if (!detailsGroup->layout()) {
            QVBoxLayout *layout = new QVBoxLayout(detailsGroup);
            detailsGroup->setLayout(layout);
        }
        detailsGroup->layout()->addWidget(detailsDisplay);
    } else {
        // NibaGroup Box itabonetse, iyishyire kuri centralwidget
        detailsDisplay->setGeometry(450, 150, 300, 200);
        detailsDisplay->setParent(ui->centralwidget);
        detailsDisplay->show();
    }

    // 3. Connecter amabouton yose
    for (QPushButton *btn : ui->centralwidget->findChildren<QPushButton*>()) {
        QString text = btn->text().toLower().trimmed();

        if (text == "create") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onCreateAccount);
        } else if (text == "search") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onSearchAccount);
        } else if (text == "deposit") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onDeposit);
        } else if (text.contains("draw")) {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onWithdraw);
        } else if (text == "balance") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onCheckBalance);
        } else if (text == "display") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onDisplayDetails);
        } else if (text == "reset") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onReset);
        } else if (text == "exit") {
            connect(btn, &QPushButton::clicked, this, &MainWindow::onExit);
        }
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Helper: Shakisha QLineEdit
static QLineEdit* getLineEditByPosition(QWidget *parent, int position) {
    QList<QLineEdit*> list = parent->findChildren<QLineEdit*>();
    if (position >= 0 && position < list.size()) {
        return list.at(position);
    }
    return nullptr;
}

// Funkisiyo yandika amakuru muri Account Details Box
void MainWindow::showInDetailsBox(const QString &text) {
    if (detailsDisplay) {
        detailsDisplay->setPlainText(text);
    }
}

// 1. Create Account
void MainWindow::onCreateAccount() {
    QLineEdit *nameEdit   = getLineEditByPosition(ui->centralwidget, 0);
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);
    QLineEdit *amountEdit = getLineEditByPosition(ui->centralwidget, 2);

    QString name = nameEdit ? nameEdit->text().trimmed() : "";
    QString accNumStr = accNumEdit ? accNumEdit->text().trimmed() : "";
    QString amountStr = amountEdit ? amountEdit->text().trimmed() : "";
    QString accType = ui->comboBox ? ui->comboBox->currentText() : "Savings";

    if (name.isEmpty()) {
        showInDetailsBox("ERROR:\nDepositor Name cannot be empty!");
        return;
    }

    bool okNum = false;
    int accNum = accNumStr.toInt(&okNum);
    if (!okNum || accNum <= 0) {
        showInDetailsBox("ERROR:\nAccount Number must be a valid positive integer!");
        return;
    }

    bool okBal = false;
    double initialBal = amountStr.toDouble(&okBal);
    if (!okBal || initialBal < 0) {
        showInDetailsBox("ERROR:\nInitial Amount must be valid (>= 0)!");
        return;
    }

    if (account.createAccount(name, accNum, accType, initialBal)) {
        QString info = QString("=== ACCOUNT CREATED ===\n\nName: %1\nAccount No: %2\nType: %3\nBalance: $%4")
        .arg(name).arg(accNum).arg(accType).arg(initialBal, 0, 'f', 2);
        showInDetailsBox(info);
    } else {
        showInDetailsBox("ERROR:\nAccount Number already exists in Database!");
    }
}

// 2. Search Account
void MainWindow::onSearchAccount() {
    QLineEdit *nameEdit   = getLineEditByPosition(ui->centralwidget, 0);
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);
    QLineEdit *amountEdit = getLineEditByPosition(ui->centralwidget, 2);

    if (!accNumEdit) return;

    bool ok;
    int accNum = accNumEdit->text().trimmed().toInt(&ok);
    if (!ok || accNum <= 0) {
        showInDetailsBox("ERROR:\nPlease enter a valid Account Number!");
        return;
    }

    QString name, type;
    double bal;
    if (account.searchAccount(accNum, name, type, bal)) {
        if (nameEdit) nameEdit->setText(name);
        if (ui->comboBox) ui->comboBox->setCurrentText(type);
        if (amountEdit) amountEdit->setText(QString::number(bal));

        QString info = QString("=== ACCOUNT DETAILS ===\n\nDepositor Name: %1\nAccount Number: %2\nAccount Type: %3\nCurrent Balance: $%4")
                           .arg(name).arg(accNum).arg(type).arg(bal, 0, 'f', 2);
        showInDetailsBox(info);
    } else {
        showInDetailsBox("ERROR:\nAccount Number not found in Database!");
    }
}

// 3. Deposit Amount
void MainWindow::onDeposit() {
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);
    QLineEdit *amountEdit = getLineEditByPosition(ui->centralwidget, 2);

    if (!accNumEdit || !amountEdit) return;

    bool okNum, okAmt;
    int accNum = accNumEdit->text().trimmed().toInt(&okNum);
    double amt = amountEdit->text().trimmed().toDouble(&okAmt);

    if (!okNum || accNum <= 0 || !okAmt || amt <= 0) {
        showInDetailsBox("ERROR:\nEnter valid Account Number and Deposit Amount!");
        return;
    }

    if (account.deposit(accNum, amt)) {
        double newBal = account.getBalance(accNum);
        QString info = QString("=== DEPOSIT SUCCESSFUL ===\n\nAccount Number: %1\nAmount Deposited: $%2\nNew Balance: $%3")
                           .arg(accNum).arg(amt, 0, 'f', 2).arg(newBal, 0, 'f', 2);
        showInDetailsBox(info);
    } else {
        showInDetailsBox("ERROR:\nDeposit Failed! Account Number does not exist.");
    }
}

// 4. Withdraw Amount
void MainWindow::onWithdraw() {
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);
    QLineEdit *amountEdit = getLineEditByPosition(ui->centralwidget, 2);

    if (!accNumEdit || !amountEdit) return;

    bool okNum, okAmt;
    int accNum = accNumEdit->text().trimmed().toInt(&okNum);
    double amt = amountEdit->text().trimmed().toDouble(&okAmt);

    if (!okNum || accNum <= 0 || !okAmt || amt <= 0) {
        showInDetailsBox("ERROR:\nEnter valid Account Number and Withdrawal Amount!");
        return;
    }

    if (account.withdraw(accNum, amt)) {
        double newBal = account.getBalance(accNum);
        QString info = QString("=== WITHDRAWAL SUCCESSFUL ===\n\nAccount Number: %1\nAmount Withdrawn: $%2\nNew Balance: $%3")
                           .arg(accNum).arg(amt, 0, 'f', 2).arg(newBal, 0, 'f', 2);
        showInDetailsBox(info);
    } else {
        showInDetailsBox("ERROR:\nWithdrawal Failed! Insufficient balance or Account Not Found.");
    }
}

// 5. Check Balance
void MainWindow::onCheckBalance() {
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);
    if (!accNumEdit) return;

    bool ok;
    int accNum = accNumEdit->text().trimmed().toInt(&ok);
    if (!ok || accNum <= 0) {
        showInDetailsBox("ERROR:\nPlease enter a valid Account Number!");
        return;
    }

    double bal = account.getBalance(accNum);
    if (bal >= 0) {
        QString info = QString("=== BALANCE CHECK ===\n\nAccount Number: %1\nCurrent Balance: $%2")
        .arg(accNum).arg(bal, 0, 'f', 2);
        showInDetailsBox(info);
    } else {
        showInDetailsBox("ERROR:\nAccount Number not found!");
    }
}

// 6. Display Details
void MainWindow::onDisplayDetails() {
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);

    if (accNumEdit && !accNumEdit->text().trimmed().isEmpty()) {
        bool ok;
        int accNum = accNumEdit->text().trimmed().toInt(&ok);
        if (ok && accNum > 0) {
            QString name, type;
            double bal;
            if (account.searchAccount(accNum, name, type, bal)) {
                QString info = QString("=== ACCOUNT DETAILS ===\n\nDepositor Name: %1\nAccount Number: %2\nAccount Type: %3\nCurrent Balance: $%4")
                .arg(name).arg(accNum).arg(type).arg(bal, 0, 'f', 2);
                showInDetailsBox(info);
                return;
            }
        }
    }

    QSqlQuery query("SELECT account_number, depositor_name, account_type, balance FROM accounts");

    QString report = "=== ALL REGISTERED ACCOUNTS ===\n\n";
    int count = 0;
    while (query.next()) {
        int accNum = query.value(0).toInt();
        QString name = query.value(1).toString();
        QString type = query.value(2).toString();
        double bal = query.value(3).toDouble();

        report += QString("#%1 | %2 | %3 | $%4\n")
                      .arg(accNum)
                      .arg(name)
                      .arg(type)
                      .arg(bal, 0, 'f', 2);
        count++;
    }

    if (count == 0) {
        report += "No account records found in Database.";
    }

    showInDetailsBox(report);
}

// 7. Reset Form
void MainWindow::onReset() {
    QLineEdit *nameEdit   = getLineEditByPosition(ui->centralwidget, 0);
    QLineEdit *accNumEdit = getLineEditByPosition(ui->centralwidget, 1);
    QLineEdit *amountEdit = getLineEditByPosition(ui->centralwidget, 2);

    if (nameEdit) nameEdit->clear();
    if (accNumEdit) accNumEdit->clear();
    if (amountEdit) amountEdit->clear();

    showInDetailsBox("");
}

// 8. Exit Application
void MainWindow::onExit() {
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Exit", "Are you sure you want to exit the system?",
        QMessageBox::Yes | QMessageBox::No
        );
    if (reply == QMessageBox::Yes) {
        close();
    }
}