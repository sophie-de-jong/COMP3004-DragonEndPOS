#include "Panel.h"
#include "ui_Panel.h"

#include <QPushButton>

Panel::Panel(Account* account, QWidget *parent)
    : QWidget(parent),
      ui(new Ui::Panel)
{
    ui->setupUi(this);
    ui->userLabel->setText("Logged in as " + account->getName());
    connect(ui->logoutButton,
            &QPushButton::clicked,
            this,
            &Panel::logoutRequested);
}

Panel::~Panel()
{
    delete ui;
}
