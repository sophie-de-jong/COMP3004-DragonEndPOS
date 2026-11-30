#include "CancelOnlineOrderControl.h"
#include "CustomerAccount.h"
#include "Order.h"
#include <QDateTime>

CancelOnlineOrderControl::CancelOnlineOrderControl(StorageManager* storage)
    : storage(storage)
{
}

QString CancelOnlineOrderControl::cancelOrder(CustomerAccount* customer)
{
    if (!customer) return "No customer is logged in.";

    Order* order = customer->getCurrentOrder();
    if (!order) return "You do not have a current order.";

    Order::Status previousStatus = order->getStatus();
    order->setStatus(Order::Cancelled);
    order->setCancelledAt(QDateTime::currentDateTime());
    if (!storage->orders.update(order)) return "Unable to cancel the order.";
    storage->orders.remove(order);

    //refund the amount charged and credit used, return points used
    customer->addAccountCredit(order->getAmountCharged() + order->getAccountCreditUsed());
    customer->addLoyaltyPoints(order->getLoyaltyPointsUsed());

    //earned points are only credited once the order is completed
    if (previousStatus == Order::Completed)
        customer->deductLoyaltyPoints(order->getLoyaltyPointsEarned());

    storage->accounts.save(customer);

    return QString();
}
