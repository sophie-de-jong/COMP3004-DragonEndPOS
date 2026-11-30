#ifndef CUSTOMPAGE_H
#define CUSTOMPAGE_H

#include <Panel.h>
#include "CustomerAccount.h"
#include <QVector>
#include <QPair>

#include "CafeMenu.h"
#include "PlaceOnlineOrderControl.h"
#include "ViewCafeMenuControl.h"
#include "ViewCustomerOnlineDashboardControl.h"
#include "CancelOnlineOrderControl.h"
#include "MenuItem.h"
#include "PlaceOnlineOrderControl.h"

QT_BEGIN_NAMESPACE
namespace Ui { class CustomerPanel; }
QT_END_NAMESPACE

class CustomerPanel : public Panel
{
    Q_OBJECT

public:
    CustomerPanel(CustomerAccount* account, StorageManager* storage, QWidget *parent = nullptr);
    ~CustomerPanel();

private slots:
    void addSelectedItem();
    void removeSelectedItem();
    void updateTotals();
    void placeOrder();
    void refreshDashboard();
    void updateContact();
    void cancelCurrentOrder();

private:
    void populateMenu();
    void populateCartList();

    Ui::CustomerPanel *customerUi;

    ViewCafeMenuControl* menuControl;
    ViewCustomerOnlineDashboardControl* dashboardControl;
    PlaceOnlineOrderControl* orderControl;
    CancelOnlineOrderControl* cancelControl;
};

#endif // CUSTOMPAGE_H
