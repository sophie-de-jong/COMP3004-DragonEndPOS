#ifndef VIEWCUSTOMERONLINEDASHBOARDCONTROL_H
#define VIEWCUSTOMERONLINEDASHBOARDCONTROL_H

#include <QVector>
#include <QString>
#include "Order.h"

class CustomerAccount;

class ViewCustomerOnlineDashboardControl
{
public:
    explicit ViewCustomerOnlineDashboardControl(CustomerAccount* customer);

    CustomerAccount* getCustomer() const;
    Order* getCurrentOrder() const;
    QVector<Order*> getOrderHistory() const;

    // Business logic for validating and updating contact info
    QString updateContactInfo(const QString& email, const QString& address);

private:
    CustomerAccount* customer;
};

#endif
