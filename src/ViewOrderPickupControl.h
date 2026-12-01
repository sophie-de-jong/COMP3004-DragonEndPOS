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
    bool pickupOrder(const int row);
    OrderQueue getPickupOrderQueue();

private:
    StorageManager* storage;
};


#endif // VIEWORDERPICKUPCONTROL_H
