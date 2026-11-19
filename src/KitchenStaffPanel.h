#ifndef KITCHENSTAFFPANEL_H
#define KITCHENSTAFFPANEL_H

#include <QVector>

#include "Panel.h"
#include "KitchenStaffAccount.h"
#include "ViewOrderQueueControl.h"
#include "StorageManager.h"


QT_BEGIN_NAMESPACE
namespace Ui { class KitchenStaffPanel; }
QT_END_NAMESPACE

class KitchenStaffPanel : public Panel
{
    Q_OBJECT

public:
    KitchenStaffPanel(KitchenStaffAccount* account, StorageManager* storage, QWidget *parent = nullptr);
    ~KitchenStaffPanel();

private slots:
    void completeOrder();
    void viewOrderDetails();

private:
    void populateOrderQueue();

    Ui::KitchenStaffPanel *kitchenStaffUi;
    ViewOrderQueueControl* viewOrderQueueControl;
};

#endif // KITCHENSTAFFPANEL_H
