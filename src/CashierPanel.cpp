#include "CashierPanel.h"
#include "ui_CashierPanel.h"

CashierPanel::CashierPanel(CashierAccount* account, QWidget *parent)
    : Panel(account, parent),
      cashierUi(new Ui::CashierPanel)
{
    cashierUi->setupUi(this);
}

CashierPanel::~CashierPanel()
{
    delete cashierUi;
}
