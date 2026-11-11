#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include "CafeMenu.h"
#include "OrderQueue.h"

class StorageManager
{
public:
    StorageManager();
    ~StorageManager();

    const QVector<Account*>& getAccounts();
    CafeMenu& getCafeMenu();
    OrderQueue& getOrderQueue();

private:
    CafeMenu cafeMenu;
    OrderQueue orderQueue;
    QVector<Account*> accounts;

    // Used by constructor to populate storage with default data (will be replaced with db in D2)
    void buildCafeMenu();
    void buildAccounts();
    void addHistoryOrder(CustomerAccount* customer,
                         Order::Status status,
                         Order::Type type,
                         const QDateTime& placedAt,
                         const QVector<QPair<QString, int>>& itemNames,
                         int pointsUsed,
                         double creditUsed);
};

#endif // STORAGEMANAGER_H
