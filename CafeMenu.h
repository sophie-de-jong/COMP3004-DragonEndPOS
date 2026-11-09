#ifndef CAFEMENU_H
#define CAFEMENU_H

#include <QVector>
#include <QQueue>
#include <QString>
#include <QPair>
#include <QDateTime>

#include "Order.h"
#include "MenuItem.h"

class Account;
class CustomerAccount;
class Ingredient;

class CafeMenu
{
public:
    explicit CafeMenu(const QVector<Account*>& accounts);
    ~CafeMenu();

    const QVector<MenuItem*>& getMenuItems() const;
    MenuItem* findMenuItem(const QString& name) const;

    const QVector<Ingredient*>& getIngredients() const;
    Ingredient* findIngredient(const QString& name) const;

    QQueue<Order*>& getKitchenQueue();

    Order* createOrder(CustomerAccount* customer,
                       Order::Type type,
                       const QDateTime& placedAt);

private:
    void buildMenu();
    void buildOrderHistories();

    Ingredient* findOrCreateIngredient(const QString& name);

    CustomerAccount* findCustomer(const QString& username) const;

    Order* addHistoryOrder(CustomerAccount* customer,
                           Order::Status status,
                           Order::Type type,
                           const QDateTime& placedAt,
                           const QVector<QPair<QString, int>>& itemNames,
                           int pointsUsed,
                           double creditUsed);

    QVector<Account*> accounts;         // borrowed
    QVector<Ingredient*> ingredients;   // owned
    QVector<MenuItem*> menuItems;       // owned
    QVector<Order*> orders;             // owned
    QQueue<Order*> kitchenQueue;
    int nextOrderNumber;
};

#endif // CAFEMENU_H
