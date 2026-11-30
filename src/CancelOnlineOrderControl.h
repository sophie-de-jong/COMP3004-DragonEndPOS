#ifndef CANCELONLINEORDERCONTROL_H
#define CANCELONLINEORDERCONTROL_H

#include <QString>
#include "StorageManager.h"

class CustomerAccount;

class CancelOnlineOrderControl
{
public:
    CancelOnlineOrderControl(StorageManager* storage);

    QString cancelOrder(CustomerAccount* customer);

private:
    StorageManager* storage;
};

#endif // CANCELONLINEORDERCONTROL_H
