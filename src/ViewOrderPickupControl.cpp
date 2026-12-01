#include "ViewOrderPickupControl.h"
#include "Order.h"


ViewOrderPickupControl::ViewOrderPickupControl(StorageManager* storage): storage(storage){}


bool ViewOrderPickupControl::boundsCheckOrderQueue(const int row)
{
    return (row < 0 || row >= storage->orders.getQueue().size());
}

bool ViewOrderPickupControl::pickupOrder(const int row)
{
    Order* order = storage->orders.getQueue().get(row);
    order->setStatus(Order::Status::PickedUp);
    return true;
}

OrderQueue ViewOrderPickupControl::getPickupOrderQueue(){
    return storage->orders.getAllCompletedOrder();
}
