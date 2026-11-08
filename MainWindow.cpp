#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "Page.h"
#include "CustomerPage.h"
#include "CustomerAccount.h"
#include "KitchenStaffPage.h"
#include "KitchenStaffAccount.h"
#include "CashierPage.h"
#include "CashierAccount.h"
#include "ManagerPage.h"
#include "ManagerAccount.h"
#include "AdminPage.h"
#include "AdminAccount.h"
#include "LoginControl.h"

#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->loginButton->setFocus();
    connect(ui->usernameEdit, &QLineEdit::returnPressed, this, &MainWindow::enter_pressed);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked() {
    enter_pressed();
}

void MainWindow::enter_pressed() {
    QString username = ui->usernameEdit->text().trimmed();
    if (!username.isEmpty()) {
        qDebug() << "Username:" << username;
        ui->usernameEdit->clear();

        LoginControl control;
        Account* account = control.login(username);
        if (!account) {
            QMessageBox::information(this, "Invalid username", "'" + username + "' is not a valid username");
            return;
        }

        Page* page;
        if (auto a = dynamic_cast<CustomerAccount*>(account)) {
            page = new CustomerPage(a);
        } else if (auto a = dynamic_cast<KitchenStaffAccount*>(account)) {
            page = new KitchenStaffPage(a);
        } else if (auto a = dynamic_cast<CashierAccount*>(account)) {
            page = new CashierPage(a);
        } else if (auto a = dynamic_cast<ManagerAccount*>(account)) {
            page = new ManagerPage(a);
        } else if (auto a = dynamic_cast<AdminAccount*>(account)) {
            page = new AdminPage(a);
        } else {
            page = new Page(account);
        }

        ui->stackedWidget->addWidget(page);
        ui->stackedWidget->setCurrentWidget(page);
        connect(page,
                &Page::logoutRequested,
                this,
                [this]() {
                    ui->stackedWidget->setCurrentIndex(0);
                });
    }
}
