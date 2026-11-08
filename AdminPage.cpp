#include "AdminPage.h"
#include "ui_AdminPage.h"

AdminPage::AdminPage(AdminAccount* account, QWidget *parent)
    : Page(account, parent),
      adminUi(new Ui::AdminPage)
{
    adminUi->setupUi(this);
}

AdminPage::~AdminPage()
{
    delete adminUi;
}
