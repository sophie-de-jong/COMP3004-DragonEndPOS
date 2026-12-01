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
    return QString();
}

QString ViewOrderQueueControl::getOrderSummary(const int row)
{
    Order* order = storage->orders.getQueue().get(row);
    return order->getIngredientSummary().join("\n");
}

OrderQueue ViewOrderQueueControl::getOrderQueue(){
    return storage->orders.getQueue();
}
