#include "ViewOrderQueueControl.h"

ViewOrderQueueControl::ViewOrderQueueControl(StorageManager* storage): storage(storage){}


bool ViewOrderQueueControl::boundsCheckOrderQueue(const int row)
{
    return (row < 0 || row >= storage->getOrderQueue().size());
}

bool ViewOrderQueueControl::completeOrder(const int row)
{
    Order* order = storage->getOrderQueue().get(row);
    order->setStatus(Order::Status::Completed);
    order->getCustomer()->addOrderToHistory(order);
    order->getCustomer()->removeCurrentOrder();
    storage->getOrderQueue().remove(order);
    return true;
}

QString ViewOrderQueueControl::getOrderSummary(const int row)
{
    Order* order = storage->getOrderQueue().get(row);
    return order->getIngredientSummary().join("\n");
}

OrderQueue ViewOrderQueueControl::getOrderQueue(){
    return storage->getOrderQueue();
}
