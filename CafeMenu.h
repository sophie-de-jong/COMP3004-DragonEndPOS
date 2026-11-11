#ifndef CAFEMENU_H
#define CAFEMENU_H

#include <QVector>
#include <QString>
#include <QPair>
#include <QDateTime>

#include "Order.h"
#include "MenuItem.h"
#include "OrderQueue.h"
#include "Account.h"
#include "CustomerAccount.h"
#include "Ingredient.h"

class CafeMenu
{
public:
    CafeMenu();
    ~CafeMenu();

    const QVector<MenuItem*>& getMenuItems() const;
    MenuItem* getMenuItem(const QString& name) const;
    void addMenuItem(MenuItem* menuItem);

    Order* createOrder(CustomerAccount* customer,
                       Order::Type type,
                       const QDateTime& placedAt);

private:
    void buildMenu();
    void buildAccounts();

    Order* addHistoryOrder(CustomerAccount* customer,
                           Order::Status status,
                           Order::Type type,
                           const QDateTime& placedAt,
                           const QVector<QPair<QString, int>>& itemNames,
                           int pointsUsed,
                           double creditUsed);

    QVector<MenuItem*> menuItems;
    QVector<Order*> orders;
    int nextOrderNumber;
};

#endif // CAFEMENU_H
