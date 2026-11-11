#include "ManagerPanel.h"
#include "ui_ManagerPanel.h"

ManagerPanel::ManagerPanel(ManagerAccount* account, QWidget *parent)
    : Panel(account, parent),
      managerUi(new Ui::ManagerPanel)
{
    managerUi->setupUi(this);
}

ManagerPanel::~ManagerPanel()
{
    delete managerUi;
}
