#include "KitchenStaffPage.h"
#include "ui_KitchenStaffPage.h"

KitchenStaffPage::KitchenStaffPage(KitchenStaffAccount* account, QWidget *parent)
    : Page(account, parent),
      kitchenStaffUi(new Ui::KitchenStaffPage)
{
    kitchenStaffUi->setupUi(this);
}

KitchenStaffPage::~KitchenStaffPage()
{
    delete kitchenStaffUi;
}
