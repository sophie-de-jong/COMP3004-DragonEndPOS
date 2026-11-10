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
#include "CafeMenu.h"

#include <QDebug>
#include <QMessageBox>

MainWindow::MainWindow(LoginControl* loginControl, CafeMenu* cafe, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , loginControl(loginControl)
    , cafe(cafe)
{
    ui->setupUi(this);
    ui->loginButton->setFocus();
    connect(ui->loginEdit, &QLineEdit::returnPressed, this, &MainWindow::enter_pressed);
}

MainWindow::~MainWindow()
{
    delete ui;
    //main.cpp owns the loginControl and cafe
}

void MainWindow::on_loginButton_clicked()
{
    enter_pressed();
}

void MainWindow::enter_pressed()
{
    const QString login = ui->loginEdit->text().trimmed();
    if (login.isEmpty())
        return;

    qDebug() << "Username:" << login;
    ui->loginEdit->clear();

    Account* account = loginControl->login(login);
    if (!account) {
        QMessageBox::information(this, "Invalid login details", "'" + login + "' is not a valid login");
        return;
    }

    Page* page;
    if (auto a = dynamic_cast<CustomerAccount*>(account)) {
        page = new CustomerPage(a, cafe);
    } else if (auto a = dynamic_cast<KitchenStaffAccount*>(account)) {
        page = new KitchenStaffPage(a, cafe);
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

    connect(page, &Page::logoutRequested, this, [this, page]() {
        ui->stackedWidget->removeWidget(page);
        page->deleteLater();
        ui->stackedWidget->setCurrentIndex(0);
    });
}

