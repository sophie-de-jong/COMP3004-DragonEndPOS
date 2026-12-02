#ifndef VIEWORDERQUEUECONTROL_H
#define VIEWORDERQUEUECONTROL_H

#include "StorageManager.h"
#include <QString>
#include <OrderQueue.h>
#include <QDebug>

class ViewOrderQueueControl{

public:
    ViewOrderQueueControl(StorageManager *storage);
    bool boundsCheckOrderQueue(const int row);
    QString completeOrder(const int row);
    QString getOrderSummary(const int row);
    QString getCustomerName(const int id);
    OrderQueue getOrderQueue();

private:
    StorageManager* storage;
};

#endif // VIEWORDERQUEUECONTROL_H
