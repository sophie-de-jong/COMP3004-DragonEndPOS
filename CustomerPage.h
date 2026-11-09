#ifndef CUSTOMPAGE_H
#define CUSTOMPAGE_H

#include <Page.h>
#include "CustomerAccount.h"
#include <QVector>
#include <QPair>

#include "CafeMenu.h"
#include "PlaceOnlineOrderControl.h"
#include "ViewCafeMenuControl.h"
#include "ViewCustomerOnlineDashboardControl.h"
#include "MenuItem.h"
#include "PlaceOnlineOrderControl.h"

QT_BEGIN_NAMESPACE
namespace Ui { class CustomerPage; }
QT_END_NAMESPACE

class CustomerPage : public Page
{
    Q_OBJECT

public:
    CustomerPage(CustomerAccount* account, CafeMenu* cafe, QWidget *parent = nullptr);
    ~CustomerPage();

private slots:
    void addSelectedItem();
    void removeSelectedItem();
    void updateTotals();
    void placeOrder();
    void refreshDashboard();
    void updateContact();

private:
    void populateMenu();
    void populateCartList();

    Ui::CustomerPage *customerUi;

    ViewCafeMenuControl* menuControl;
    ViewCustomerOnlineDashboardControl* dashboardControl;
    PlaceOnlineOrderControl* orderControl;

    QVector<QPair<MenuItem*, int>> cart;
};

#endif // CUSTOMPAGE_H
