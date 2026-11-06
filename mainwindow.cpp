#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->loginButton->setFocus();
    ui->stackedWidget->setCurrentIndex(0);
    connect(ui->username, &QLineEdit::returnPressed, this, &MainWindow::enter_pressed);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_loginButton_clicked() {
    QString username = ui->username->text().trimmed();
    if (!username.isEmpty()) {
        ui->username->clear();
        ui->loggedInLabel->setText("Logged in as " + username + " (Customer)");
        ui->stackedWidget->setCurrentIndex(1);
        qDebug() << "Username:" << username;
    }
}

void MainWindow::enter_pressed() {
    QString username = ui->username->text().trimmed();
    if (!username.isEmpty()) {
        ui->username->clear();
        ui->loggedInLabel->setText("Logged in as " + username + " (Customer)");
        ui->stackedWidget->setCurrentIndex(1);
        qDebug() << "Username:" << username;
    }
}
