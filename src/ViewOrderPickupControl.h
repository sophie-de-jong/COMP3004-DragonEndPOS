#ifndef VIEWORDERPICKUPCONTROL_H
#define VIEWORDERPICKUPCONTROL_H

#include "StorageManager.h"
#include <QString>
#include <OrderQueue.h>
#include <QDebug>

class ViewOrderPickupControl{

public:
    ViewOrderPickupControl(StorageManager *storage);
    bool boundsCheckOrderQueue(const int row);
    QString pickupOrder(const int row);
    QString getCustomerName(const int id);
    OrderQueue getPickupOrderQueue();

private:
    StorageManager* storage;
};


#endif // VIEWORDERPICKUPCONTROL_H
