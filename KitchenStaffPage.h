#ifndef KITCHENSTAFFPAGE_H
#define KITCHENSTAFFPAGE_H

#include <QVector>

#include "Page.h"
#include "KitchenStaffAccount.h"
#include "CafeMenu.h"


QT_BEGIN_NAMESPACE
namespace Ui { class KitchenStaffPage; }
QT_END_NAMESPACE

class KitchenStaffPage : public Page
{
    Q_OBJECT

public:
    KitchenStaffPage(KitchenStaffAccount* account, CafeMenu* cafe, QWidget *parent = nullptr);
    ~KitchenStaffPage();

private slots:
    void completeOrder();
    void toggleDetails();

private:
    void populateOrderQueue();

    Ui::KitchenStaffPage *kitchenStaffUi;

    OrderQueue* orderQueue;
};

#endif // KITCHENSTAFFPAGE_H
