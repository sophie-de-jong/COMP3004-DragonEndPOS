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
    explicit CafeMenu(const QVector<Account*>& accounts);
    ~CafeMenu();

    const QVector<MenuItem*>& getMenuItems() const;
    MenuItem* findMenuItem(const QString& name) const;

    const QVector<Ingredient*>& getIngredients() const;
    Ingredient* findIngredient(const QString& name) const;

    // Replaces getKitchenQueue()
    OrderQueue* getOrderQueue() const;

    Order* createOrder(CustomerAccount* customer,
                       Order::Type type,
                       const QDateTime& placedAt);

private:
    void buildMenu();
    void buildOrderHistories();
    void buildOrderCurrent();

    Ingredient* findOrCreateIngredient(const QString& name);

    CustomerAccount* findCustomer(const QString& username) const;

    Order* addHistoryOrder(CustomerAccount* customer,
                           Order::Status status,
                           Order::Type type,
                           const QDateTime& placedAt,
                           const QVector<QPair<QString, int>>& itemNames,
                           int pointsUsed,
                           double creditUsed);

    QVector<Account*> accounts;
    QVector<Ingredient*> ingredients;
    QVector<MenuItem*> menuItems;
    QVector<Order*> orders;

    OrderQueue* orderQueue;
    int nextOrderNumber;
};

#endif // CAFEMENU_H
