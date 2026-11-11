#ifndef VIEWCUSTOMERONLINEDASHBOARDCONTROL_H
#define VIEWCUSTOMERONLINEDASHBOARDCONTROL_H

#include <QVector>
#include <QString>
#include "Order.h"

class CustomerAccount;

class ViewCustomerOnlineDashboardControl
{
public:
    ViewCustomerOnlineDashboardControl(CustomerAccount* customer);

    CustomerAccount* getCustomer() const;
    Order* getCurrentOrder() const;
    QVector<Order*> getOrderHistory() const;
    bool updateEmail(const QString& email);
    bool updateAddress(const QString& address);

private:
    CustomerAccount* customer;
};

#endif
