#ifndef STORAGEMANAGER_H
#define STORAGEMANAGER_H

#include "AccountRepository.h"
#include "MenuItemRepository.h"
#include "OrderRepository.h"
#include "QSqlDatabase"

class StorageManager
{
public:
    StorageManager();

    AccountRepository accounts;
    MenuItemRepository menuItems;
    OrderRepository orders;

private:
    QSqlDatabase db;
};

#endif // STORAGEMANAGER_H
