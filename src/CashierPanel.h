#ifndef CASHIERPANEL_H
#define CASHIERPANEL_H

#include <QVector>

#include <Panel.h>
#include <CashierAccount.h>
#include <ViewOrderPickupControl.h>
#include <StorageManager.h>

QT_BEGIN_NAMESPACE
namespace Ui { class CashierPanel; }
QT_END_NAMESPACE

class CashierPanel : public Panel
{
    Q_OBJECT

public:
    CashierPanel(CashierAccount* account, StorageManager* storage, QWidget *parent = nullptr);
    ~CashierPanel();

private slots:
    void pickupOrder();

private:
    void populateOrderPickup();

    Ui::CashierPanel *cashierUi;
    ViewOrderPickupControl* viewOrderPickupControl;
};

#endif // CASHIERPANEL_H
