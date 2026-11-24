#include "ViewCustomerOnlineDashboardControl.h"
#include "CustomerAccount.h"
#include <algorithm>

ViewCustomerOnlineDashboardControl::ViewCustomerOnlineDashboardControl(StorageManager* storage, CustomerAccount* customer)
    : storage(storage), customer(customer)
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

    QVector<Order*> history = storage->orders.getHistory(customer->getId());

    //sort newest first
    std::sort(history.begin(), history.end(),
              [](Order* a, Order* b) { return a->getPlacedAt() > b->getPlacedAt(); });

    return history;
}

bool ViewCustomerOnlineDashboardControl::updateEmail(const QString &email)
{
    if (email.isEmpty() || !email.contains('@')) {
        return false;
    }

    customer->setEmail(email);
    return true;
}

bool ViewCustomerOnlineDashboardControl::updateAddress(const QString &address)
{
    if (address.isEmpty()) {
        return false;
    }

    customer->setHomeAddress(address);
    return true;
}
