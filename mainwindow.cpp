#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QApplication>
#include <QHeaderView>
#include <QDialog>
#include <QFormLayout>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QDialogButtonBox>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), currentAccount(nullptr) {
    setupUI();
    applyStylesheet();

    // Accounts z'akarorero muri Database
    database.append(BankAccount("Edmond NYISHUYIMANA", 10029384, "Savings", 1250.00));
    database.append(BankAccount("Jean Claude", 10029385, "Current", 850.50));
    database.append(BankAccount("Marie Rose", 10029386, "Savings", 3400.00));

    refreshTable(database);
    if (!database.isEmpty()) {
        currentAccount = &database[0];
        updateDashboard(*currentAccount);
    }

    statusBar()->showMessage("Ready. System loaded with demo accounts.");
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // 1. ACCOUNT ACTIONS & SEARCH
    QGroupBox *boxSearch = new QGroupBox("ACCOUNT ACTIONS & SEARCH", this);
    QHBoxLayout *layoutSearch = new QHBoxLayout(boxSearch);

    QLabel *lblSearch = new QLabel("Search (Name or Acc No):", this);
    searchInput = new QLineEdit(this);
    searchInput->setPlaceholderText("Enter name or account number...");

    QPushButton *btnSearch = new QPushButton("Search", this);
    QPushButton *btnCreate = new QPushButton("+ Create New Account", this);

    btnSearch->setObjectName("searchButton");
    btnCreate->setObjectName("createButton");

    layoutSearch->addWidget(lblSearch);
    layoutSearch->addWidget(searchInput);
    layoutSearch->addWidget(btnSearch);
    layoutSearch->addWidget(btnCreate);

    // 2. ACCOUNT SUMMARY
    QGroupBox *boxSummary = new QGroupBox("ACCOUNT SUMMARY", this);
    QGridLayout *layoutSummary = new QGridLayout(boxSummary);

    lblHolderVal = new QLabel("-", this);
    lblAccNumVal = new QLabel("-", this);
    lblTypeVal = new QLabel("-", this);
    lblBalanceVal = new QLabel("-", this);

    lblHolderVal->setStyleSheet("font-weight: bold; font-size: 14px; color: #0F172A;");
    lblAccNumVal->setStyleSheet("font-weight: bold; font-size: 14px; color: #0F172A;");
    lblTypeVal->setStyleSheet("font-weight: bold; font-size: 14px; color: #0F172A;");
    lblBalanceVal->setStyleSheet("font-weight: bold; font-size: 14px; color: #10B981;");

    layoutSummary->addWidget(new QLabel("Depositor Name:", this), 0, 0);
    layoutSummary->addWidget(lblHolderVal, 0, 1);
    layoutSummary->addWidget(new QLabel("Account No:", this), 0, 2);
    layoutSummary->addWidget(lblAccNumVal, 0, 3);

    layoutSummary->addWidget(new QLabel("Account Type:", this), 1, 0);
    layoutSummary->addWidget(lblTypeVal, 1, 1);
    layoutSummary->addWidget(new QLabel("Balance:", this), 1, 2);
    layoutSummary->addWidget(lblBalanceVal, 1, 3);

    // 3. TRANSACTIONS
    QGroupBox *boxTrans = new QGroupBox("TRANSACTIONS", this);
    QVBoxLayout *layoutTrans = new QVBoxLayout(boxTrans);

    QHBoxLayout *amountLayout = new QHBoxLayout();
    amountLayout->addWidget(new QLabel("Enter Amount ($):", this));
    amountInput = new QLineEdit(this);
    amountInput->setPlaceholderText("250.00");
    amountLayout->addWidget(amountInput);

    QHBoxLayout *btnTransLayout = new QHBoxLayout();
    QPushButton *btnDeposit = new QPushButton("Deposit", this);
    QPushButton *btnWithdraw = new QPushButton("Withdraw", this);
    QPushButton *btnCheck = new QPushButton("Check Balance", this);
    QPushButton *btnDisplay = new QPushButton("Display All Details", this);

    btnDeposit->setObjectName("depositButton");
    btnWithdraw->setObjectName("withdrawButton");
    btnCheck->setObjectName("checkButton");
    btnDisplay->setObjectName("displayButton");

    btnTransLayout->addWidget(btnDeposit);
    btnTransLayout->addWidget(btnWithdraw);
    btnTransLayout->addWidget(btnCheck);
    btnTransLayout->addWidget(btnDisplay);

    layoutTrans->addLayout(amountLayout);
    layoutTrans->addLayout(btnTransLayout);

    // 4. ACCOUNTS TABLE & SEARCH RESULTS
    QGroupBox *boxLog = new QGroupBox("ACCOUNTS DATABASE & SEARCH RESULTS (Click a row to select)", this);
    QVBoxLayout *layoutLog = new QVBoxLayout(boxLog);

    accountsTable = new QTableWidget(this);
    accountsTable->setColumnCount(4);
    QStringList headers = {"Account No", "Depositor Name", "Type", "Balance"};
    accountsTable->setHorizontalHeaderLabels(headers);
    accountsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    accountsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    accountsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layoutLog->addWidget(accountsTable);

    // 5. BOTTOM ACTIONS
    QHBoxLayout *layoutBottom = new QHBoxLayout();
    QPushButton *btnReset = new QPushButton("Reset Fields", this);
    QPushButton *btnExit = new QPushButton("Exit System", this);

    btnReset->setObjectName("resetButton");
    btnExit->setObjectName("exitButton");

    layoutBottom->addWidget(btnReset);
    layoutBottom->addWidget(btnExit);

    // Assembly Layout
    mainLayout->addWidget(boxSearch);
    mainLayout->addWidget(boxSummary);
    mainLayout->addWidget(boxTrans);
    mainLayout->addWidget(boxLog);
    mainLayout->addLayout(layoutBottom);

    setCentralWidget(centralWidget);
    setWindowTitle("BANK ACCOUNT MANAGEMENT SYSTEM");
    resize(880, 650);

    // CONNECTIONS
    connect(btnCreate, &QPushButton::clicked, this, &MainWindow::onCreateAccount);
    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::onSearchAccount);
    connect(btnDeposit, &QPushButton::clicked, this, &MainWindow::onDeposit);
    connect(btnWithdraw, &QPushButton::clicked, this, &MainWindow::onWithdraw);
    connect(btnCheck, &QPushButton::clicked, this, &MainWindow::onCheckBalance);
    connect(btnDisplay, &QPushButton::clicked, this, &MainWindow::onDisplayDetails);
    connect(btnReset, &QPushButton::clicked, this, &MainWindow::onReset);
    connect(btnExit, &QPushButton::clicked, this, &MainWindow::onExit);

    // Auto-search (Filter live)
    connect(searchInput, &QLineEdit::textChanged, this, &MainWindow::onSearchAccount);

    // Selection muri Table
    connect(accountsTable, &QTableWidget::cellClicked, this, &MainWindow::onTableAccountSelected);
}

void MainWindow::updateDashboard(const BankAccount &acc) {
    lblHolderVal->setText(acc.getDepositorName());
    lblAccNumVal->setText(QString::number(acc.getAccountNumber()));
    lblTypeVal->setText(acc.getAccountType());
    lblBalanceVal->setText(acc.getBalanceString());
}

void MainWindow::refreshTable(const QList<BankAccount> &accountsToDisplay) {
    accountsTable->setRowCount(0);
    for (int i = 0; i < accountsToDisplay.size(); ++i) {
        accountsTable->insertRow(i);
        accountsTable->setItem(i, 0, new QTableWidgetItem(QString::number(accountsToDisplay[i].getAccountNumber())));
        accountsTable->setItem(i, 1, new QTableWidgetItem(accountsToDisplay[i].getDepositorName()));
        accountsTable->setItem(i, 2, new QTableWidgetItem(accountsToDisplay[i].getAccountType()));
        accountsTable->setItem(i, 3, new QTableWidgetItem(accountsToDisplay[i].getBalanceString()));
    }
}

BankAccount* MainWindow::findAccount(int accNum) {
    for (int i = 0; i < database.size(); ++i) {
        if (database[i].getAccountNumber() == accNum) {
            return &database[i];
        }
    }
    return nullptr;
}

// CREATE ACCOUNT FORM
void MainWindow::onCreateAccount() {
    QDialog dialog(this);
    dialog.setWindowTitle("Create New Account");
    dialog.setMinimumWidth(380);

    dialog.setStyleSheet(R"(
        QDialog {
            background-color: #1E293B;
        }
        QLabel {
            color: #FFFFFF;
            font-weight: bold;
            font-size: 13px;
        }
        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox {
            background-color: #FFFFFF;
            color: #0F172A;
            border: 1.5px solid #CBD5E1;
            border-radius: 4px;
            padding: 6px;
            font-size: 12px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {
            border: 2px solid #0EA5E9;
        }
        QPushButton {
            background-color: #10B981;
            color: #FFFFFF;
            font-weight: bold;
            border-radius: 4px;
            padding: 8px 16px;
            min-width: 80px;
        }
        QPushButton:hover {
            background-color: #059669;
        }
    )");

    QFormLayout formLayout(&dialog);
    formLayout.setSpacing(12);

    QLineEdit *txtName = new QLineEdit(&dialog);
    txtName->setPlaceholderText("Enter depositor full name...");

    QSpinBox *spinAccNum = new QSpinBox(&dialog);
    spinAccNum->setRange(1, 99999999);
    spinAccNum->setValue(10029387);

    QComboBox *comboType = new QComboBox(&dialog);
    comboType->addItems({"Savings", "Current"});

    QDoubleSpinBox *spinDeposit = new QDoubleSpinBox(&dialog);
    spinDeposit->setRange(0.0, 1000000.0);
    spinDeposit->setDecimals(2);
    spinDeposit->setValue(100.00);

    formLayout.addRow("Depositor Name:", txtName);
    formLayout.addRow("Account Number:", spinAccNum);
    formLayout.addRow("Account Type:", comboType);
    formLayout.addRow("Initial Deposit ($):", spinDeposit);

    QDialogButtonBox buttonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, Qt::Horizontal, &dialog);
    formLayout.addRow(&buttonBox);

    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {
        QString name = txtName->text().trimmed();
        int accNum = spinAccNum->value();
        QString type = comboType->currentText();
        double initDep = spinDeposit->value();

        if (name.isEmpty()) {
            QMessageBox::warning(this, "Validation Error", "Depositor Name cannot be empty!");
            return;
        }

        if (findAccount(accNum) != nullptr) {
            QMessageBox::warning(this, "Validation Error", QString("Account Number #%1 already exists!").arg(accNum));
            return;
        }

        BankAccount newAcc(name, accNum, type, initDep);
        database.append(newAcc);

        refreshTable(database);
        currentAccount = &database.last();
        updateDashboard(*currentAccount);

        statusBar()->showMessage(QString("Account #%1 created successfully!").arg(accNum));
        QMessageBox::information(this, "Success", "Account created successfully!");
    }
}

void MainWindow::onSearchAccount() {
    QString query = searchInput->text().trimmed();
    if (query.isEmpty()) {
        refreshTable(database);
        return;
    }

    QList<BankAccount> searchResults;
    for (const auto &acc : database) {
        if (acc.getDepositorName().contains(query, Qt::CaseInsensitive) ||
            QString::number(acc.getAccountNumber()).contains(query)) {
            searchResults.append(acc);
        }
    }

    refreshTable(searchResults);

    if (!searchResults.isEmpty()) {
        currentAccount = findAccount(searchResults[0].getAccountNumber());
        if (currentAccount) updateDashboard(*currentAccount);
        statusBar()->showMessage(QString("Found %1 matching account(s).").arg(searchResults.size()));
    } else {
        statusBar()->showMessage("No matching accounts found.");
    }
}

void MainWindow::onTableAccountSelected(int row, int column) {
    Q_UNUSED(column);
    QTableWidgetItem *item = accountsTable->item(row, 0);
    if (item) {
        int accNum = item->text().toInt();
        BankAccount *acc = findAccount(accNum);
        if (acc) {
            currentAccount = acc;
            updateDashboard(*currentAccount);
            statusBar()->showMessage(QString("Selected Account #%1").arg(accNum));
        }
    }
}

void MainWindow::onDeposit() {
    if (!currentAccount) {
        QMessageBox::warning(this, "Error", "No account selected!");
        return;
    }
    bool ok;
    double amount = amountInput->text().toDouble(&ok);
    if (ok && currentAccount->deposit(amount)) {
        updateDashboard(*currentAccount);
        refreshTable(database);
        amountInput->clear();
        statusBar()->showMessage("Deposit successful!");
        QMessageBox::information(this, "Success", QString("Deposited $%1 successfully!").arg(amount));
    } else {
        QMessageBox::warning(this, "Error", "Please enter a valid positive amount.");
    }
}

void MainWindow::onWithdraw() {
    if (!currentAccount) {
        QMessageBox::warning(this, "Error", "No account selected!");
        return;
    }
    bool ok;
    double amount = amountInput->text().toDouble(&ok);
    if (ok && currentAccount->withdraw(amount)) {
        updateDashboard(*currentAccount);
        refreshTable(database);
        amountInput->clear();
        statusBar()->showMessage("Withdrawal successful!");
        QMessageBox::information(this, "Success", QString("Withdrew $%1 successfully!").arg(amount));
    } else {
        QMessageBox::critical(this, "Error", "Insufficient balance or invalid amount!");
    }
}

void MainWindow::onCheckBalance() {
    if (currentAccount) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Balance Information");
        msgBox.setText(QString("Depositor: %1\nAccount No: %2\nCurrent Balance: %3")
                           .arg(currentAccount->getDepositorName())
                           .arg(currentAccount->getAccountNumber())
                           .arg(currentAccount->getBalanceString()));
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStyleSheet(R"(
            QMessageBox { background-color: #1E293B; }
            QLabel { color: #FFFFFF; font-size: 13px; font-weight: bold; }
            QPushButton { background-color: #0EA5E9; color: #FFFFFF; font-weight: bold; border-radius: 4px; padding: 6px 16px; }
        )");
        msgBox.exec();
    } else {
        QMessageBox::warning(this, "Error", "No account selected!");
    }
}

void MainWindow::onDisplayDetails() {
    if (currentAccount) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Full Account Details");
        msgBox.setText(currentAccount->getAccountDetails());
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStyleSheet(R"(
            QMessageBox {
                background-color: #1E293B;
            }
            QLabel {
                color: #FFFFFF;
                font-size: 13px;
                font-weight: bold;
                font-family: 'Consolas', 'Courier New', monospace;
            }
            QPushButton {
                background-color: #0EA5E9;
                color: #FFFFFF;
                font-weight: bold;
                border-radius: 4px;
                padding: 6px 16px;
            }
        )");
        msgBox.exec();
    } else {
        QMessageBox::warning(this, "Error", "No account selected!");
    }
}

void MainWindow::onReset() {
    searchInput->clear();
    amountInput->clear();
    refreshTable(database);
    statusBar()->showMessage("All input fields reset.");
}

void MainWindow::onExit() {
    if (QMessageBox::question(this, "Exit System", "Are you sure you want to exit?",
                              QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes) {
        QApplication::quit();
    }
}

void MainWindow::applyStylesheet() {
    QString qss = R"(
        QMainWindow { background-color: #F8FAFC; }

        QMessageBox {
            background-color: #1E293B;
        }
        QMessageBox QLabel {
            color: #FFFFFF;
            font-size: 13px;
            font-weight: bold;
            font-family: 'Consolas', 'Courier New', monospace;
        }

        QGroupBox {
            font-weight: bold; font-size: 11px; color: #1E293B;
            border: 1px solid #CBD5E1; border-radius: 6px;
            margin-top: 10px; padding-top: 12px; background-color: #FFFFFF;
        }

        QLabel { color: #334155; font-weight: 600; font-size: 12px; }

        QLineEdit {
            background-color: #FFFFFF; color: #0F172A;
            border: 1.5px solid #94A3B8; border-radius: 4px;
            padding: 6px 10px; font-size: 13px;
        }

        QLineEdit:focus { border: 2px solid #0EA5E9; background-color: #F0F9FF; }

        QPushButton {
            font-weight: bold; font-size: 12px; padding: 8px 14px;
            border-radius: 5px; color: #FFFFFF; border: none; background-color: #0EA5E9;
        }

        QPushButton#searchButton, QPushButton#checkButton, QPushButton#displayButton { background-color: #0EA5E9; }
        QPushButton#createButton, QPushButton#depositButton { background-color: #10B981; }
        QPushButton#withdrawButton { background-color: #F59E0B; }
        QPushButton#resetButton { background-color: #64748B; }
        QPushButton#exitButton { background-color: #EF4444; }

        QPushButton:hover { opacity: 0.85; }

        QTableWidget {
            background-color: #FFFFFF; color: #0F172A;
            gridline-color: #E2E8F0; selection-background-color: #0EA5E9; selection-color: white;
            font-size: 12px; border: 1px solid #CBD5E1; border-radius: 4px;
        }

        QHeaderView::section {
            background-color: #1E293B; color: white;
            font-weight: bold; padding: 5px; border: none;
        }

        QStatusBar { background-color: #E2E8F0; color: #0F172A; font-weight: bold; }
    )";
    this->setStyleSheet(qss);
}