#ifndef VIEWCUSTOMERONLINEDASHBOARDCONTROL_H
#define VIEWCUSTOMERONLINEDASHBOARDCONTROL_H

#include <QVector>
#include <QString>
#include "Order.h"
#include "StorageManager.h"

class CustomerAccount;

class ViewCustomerOnlineDashboardControl
{
public:
    ViewCustomerOnlineDashboardControl(StorageManager* storage, CustomerAccount* customer);

    CustomerAccount* getCustomer() const;
    Order* getCurrentOrder() const;
    QVector<Order*> getOrderHistory() const;
    bool updateEmail(const QString& email);
    bool updateAddress(const QString& address);

private:
    StorageManager* storage;
    CustomerAccount* customer;
};

#endif
