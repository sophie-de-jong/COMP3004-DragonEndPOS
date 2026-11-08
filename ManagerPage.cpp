#include "ManagerPage.h"
#include "ui_ManagerPage.h"

ManagerPage::ManagerPage(ManagerAccount* account, QWidget *parent)
    : Page(account, parent),
      managerUi(new Ui::ManagerPage)
{
    managerUi->setupUi(this);
}

ManagerPage::~ManagerPage()
{
    delete managerUi;
}
