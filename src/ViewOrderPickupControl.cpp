#include "ViewOrderPickupControl.h"
#include "Order.h"


ViewOrderPickupControl::ViewOrderPickupControl(StorageManager* storage): storage(storage){}


bool ViewOrderPickupControl::boundsCheckOrderQueue(const int row)
{
    return (row < 0 || row >= storage->orders.getAllCompletedOrder().size());
}

QString ViewOrderPickupControl::pickupOrder(const int row)
{
    Order* order = storage->orders.getAllCompletedOrder().get(row);
    order->setStatus(Order::Status::PickedUp);
    order->setFinishedAt(QDateTime::currentDateTime());
    if (auto* account = dynamic_cast<CustomerAccount*>(storage->accounts.get(order->getCustomerId()))) {
            account->addLoyaltyPoints(order->getLoyaltyPointsEarned());
            storage->accounts.save(account);
    }
    if (!storage->orders.update(order)) return "Unable to pick up the order.";
    return QString();
}

QString ViewOrderPickupControl::getCustomerName(const int id){
    return storage->accounts.get(id)->getName();
}

OrderQueue ViewOrderPickupControl::getPickupOrderQueue(){
    return storage->orders.getAllCompletedOrder();
}
