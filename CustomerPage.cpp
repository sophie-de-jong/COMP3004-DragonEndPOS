#include "CustomerPage.h"
#include "ui_CustomerPage.h"

CustomerPage::CustomerPage(CustomerAccount* account, QWidget *parent)
    : Page(account, parent),
      customerUi(new Ui::CustomerPage)
{
    customerUi->setupUi(this);
}

CustomerPage::~CustomerPage()
{
    delete customerUi;
}
