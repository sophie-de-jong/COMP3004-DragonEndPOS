#include "Page.h"
#include "ui_Page.h"

#include <QPushButton>

Page::Page(Account* account, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Page)
{
    ui->setupUi(this);
    ui->userLabel->setText("Logged in as " + account->getName());
    connect(ui->logoutButton,
            &QPushButton::clicked,
            this,
            &Page::logoutRequested);
}

Page::~Page()
{
    delete ui;
}
