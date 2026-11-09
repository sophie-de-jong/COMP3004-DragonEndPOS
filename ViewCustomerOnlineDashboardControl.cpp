#include "ViewCustomerOnlineDashboardControl.h"
#include "CustomerAccount.h"
#include <algorithm>

ViewCustomerOnlineDashboardControl::ViewCustomerOnlineDashboardControl(CustomerAccount* customer)
    : customer(customer)
{
}

CustomerAccount* ViewCustomerOnlineDashboardControl::getCustomer() const
{
    return customer;
}

Order* ViewCustomerOnlineDashboardControl::getCurrentOrder() const
{
    if (!customer) return nullptr;
    return customer->getCurrentOrder();
}

QVector<Order*> ViewCustomerOnlineDashboardControl::getOrderHistory() const
{
    if (!customer) return QVector<Order*>();

    QVector<Order*> history = customer->getOrderHistory();

    //sort newest first
    std::sort(history.begin(), history.end(),
              [](Order* a, Order* b) { return a->getPlacedAt() > b->getPlacedAt(); });

    return history;
}

QString ViewCustomerOnlineDashboardControl::updateContactInfo(const QString& email, const QString& address)
{
    if (email.isEmpty() || !email.contains('@')) {
        return "Please enter a valid email address.";
    }
    if (address.isEmpty()) {
        return "Please enter your home address.";
    }

    customer->setEmail(email);
    customer->setHomeAddress(address);
    return QString(); //empty string means success
}
