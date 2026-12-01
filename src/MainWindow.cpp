#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "Panel.h"
#include "CustomerPanel.h"
#include "CustomerAccount.h"
#include "KitchenStaffPanel.h"
#include "KitchenStaffAccount.h"
#include "CashierPanel.h"
#include "CashierAccount.h"
#include "ManagerPanel.h"
#include "ManagerAccount.h"
#include "AdminPanel.h"
#include "AdminAccount.h"
#include "LoginControl.h"
#include "CafeMenu.h"

#include <QMessageBox>

MainWindow::MainWindow(MainControl control, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , control(control)
{
    ui->setupUi(this);
    ui->loginButton->setFocus();
    connect(ui->loginEdit, &QLineEdit::returnPressed, this, &MainWindow::enter_pressed);
}

MainWindow::~MainWindow()
{
    delete ui;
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

    ui->loginEdit->clear();

    LoginControl loginControl(control.getStorage());

    Account* account = loginControl.login(login);
    if (!account) {
        QMessageBox::information(this, "Invalid login details", "'" + login + "' is not a valid login");
        return;
    }

    Panel* panel;
    if (auto a = dynamic_cast<CustomerAccount*>(account)) {
        panel = new CustomerPanel(a, control.getStorage());
    } else if (auto a = dynamic_cast<KitchenStaffAccount*>(account)) {
        panel = new KitchenStaffPanel(a, control.getStorage());
    } else if (auto a = dynamic_cast<CashierAccount*>(account)) {
        panel = new CashierPanel(a, control.getStorage());
    } else if (auto a = dynamic_cast<ManagerAccount*>(account)) {
        panel = new ManagerPanel(a, control.getStorage());
    } else if (auto a = dynamic_cast<AdminAccount*>(account)) {
        panel = new AdminPanel(a);
    } else {
        panel = new Panel(account);
    }

    ui->stackedWidget->addWidget(panel);
    ui->stackedWidget->setCurrentWidget(panel);

    connect(panel, &Panel::logoutRequested, this, [this, panel]() {
        ui->stackedWidget->removeWidget(panel);
        panel->deleteLater();
        ui->stackedWidget->setCurrentIndex(0);
    });
}

