#include "ViewOrderQueueControl.h"
#include <Order.h>

ViewOrderQueueControl::ViewOrderQueueControl(StorageManager* storage): storage(storage){}


bool ViewOrderQueueControl::boundsCheckOrderQueue(const int row)
{
    return (row < 0 || row >= storage->orders.getQueue().size());
}

bool ViewOrderQueueControl::completeOrder(const int row)
{
    Order* order = storage->orders.getQueue().get(row);
    order->setStatus(Order::Status::Completed);
    storage->orders.remove(order);
    return true;
}

QString ViewOrderQueueControl::getOrderSummary(const int row)
{
    Order* order = storage->orders.getQueue().get(row);
    return order->getIngredientSummary().join("\n");
}

OrderQueue ViewOrderQueueControl::getOrderQueue(){
    return storage->orders.getQueue();
}
