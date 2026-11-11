#include "AdminPanel.h"
#include "ui_AdminPanel.h"

AdminPanel::AdminPanel(AdminAccount* account, QWidget *parent)
    : Panel(account, parent),
      adminUi(new Ui::AdminPanel)
{
    adminUi->setupUi(this);
}

AdminPanel::~AdminPanel()
{
    delete adminUi;
}
