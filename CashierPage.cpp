#include "CashierPage.h"
#include "ui_CashierPage.h"

CashierPage::CashierPage(CashierAccount* account, QWidget *parent)
    : Page(account, parent),
      cashierUi(new Ui::CashierPage)
{
    cashierUi->setupUi(this);
}

CashierPage::~CashierPage()
{
    delete cashierUi;
}
