#include "ViewOrderQueueControl.h"
#include <Order.h>

ViewOrderQueueControl::ViewOrderQueueControl(StorageManager* storage): storage(storage){}


bool ViewOrderQueueControl::boundsCheckOrderQueue(const int row)
{
    return (row < 0 || row >= storage->orders.getQueue().size());
}

QString ViewOrderQueueControl::completeOrder(const int row)
{
    Order* order = storage->orders.getQueue().get(row);
    order->setStatus(Order::Status::Completed);
    if (!storage->orders.update(order)) return "Unable to complete the order.";
    storage->orders.remove(order);

    //earned points are credited once the order is completed
    if (auto* account = dynamic_cast<CustomerAccount*>(storage->accounts.get(order->getCustomerId()))) {
        account->addLoyaltyPoints(order->getLoyaltyPointsEarned());
        storage->accounts.save(account);
        delete account;
    }

    return QString();
}

QString ViewOrderQueueControl::getOrderSummary(const int row)
{
    Order* order = storage->orders.getQueue().get(row);
    return order->getIngredientSummary().join("\n");
}

QString ViewOrderQueueControl::getCustomerName(const int id)
{
    Account* account = storage->accounts.get(id);
    if (!account) return "Unknown";

    QString name = account->getName();
    delete account;
    return name;
}

OrderQueue ViewOrderQueueControl::getOrderQueue(){
    return storage->orders.getQueue();
}
