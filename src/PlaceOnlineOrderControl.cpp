#include "PlaceOnlineOrderControl.h"
#include "CafeMenu.h"
#include "CustomerAccount.h"
#include "Order.h"
#include <QDateTime>
#include <cmath>
#include <QDebug>

PlaceOnlineOrderControl::PlaceOnlineOrderControl(StorageManager* storage)
    : storage(storage), cart()
{
}

PlaceOnlineOrderControl::OrderSummary PlaceOnlineOrderControl::calculateSummary(
    double subtotal, int availablePoints, double availableCredit, int requestedPoints, double requestedCredit)
{
    OrderSummary summary;
    summary.subtotal = qRound(subtotal * 100.0) / 100.0;
    summary.tax = qRound(subtotal * Order::TaxRate * 100.0) / 100.0;
    summary.finalPrice = summary.subtotal + summary.tax;

    summary.maxPointsAllowed = Order::maxRedeemablePoints(subtotal, availablePoints);

    //Cap points to what the user requested, have, and the rule max
    int usablePoints = qBound(0, requestedPoints, summary.maxPointsAllowed);

    double remainingAfterPoints = summary.finalPrice - usablePoints;
    summary.maxCreditAllowed = qMin(availableCredit, remainingAfterPoints);

    double usableCredit = qBound(0.0, requestedCredit, summary.maxCreditAllowed);
    summary.amountToPay = summary.finalPrice - usablePoints - usableCredit;
    if (summary.amountToPay < 0.0) summary.amountToPay = 0.0;

    return summary;
}

QString PlaceOnlineOrderControl::placeOrder(CustomerAccount* customer, int pointsUsed, double creditUsed)
{
    if (!customer) return "No customer is logged in.";
    if (customer->getCurrentOrder()) return "Only one order can be placed at a time.";
    if (cart.isEmpty()) return "Your order is empty.";

    double subtotal = 0.0;
    for (const auto& item : cart) {
        subtotal += item.getPrice();
    }

    //validate the numbers passed from the UI
    OrderSummary summary = calculateSummary(subtotal, customer->getLoyaltyPointsBalance(), customer->getAccountCreditBalance(), pointsUsed, creditUsed);

    if (pointsUsed > summary.maxPointsAllowed) return "Invalid loyalty points amount.";
    if (creditUsed > summary.maxCreditAllowed) return "Invalid account credit amount.";

    Order* order = new Order(customer->getId(), Order::Online, QDateTime::currentDateTime());
    for (const auto& item : cart) order->addItem(item);
    order->applyPayment(pointsUsed, creditUsed);
    if (!storage->orders.add(order)) {
        delete order;
        return "Unable to save the order.";
    }

    customer->deductLoyaltyPoints(pointsUsed);
    customer->deductAccountCredit(creditUsed);
    customer->setCurrentOrder(order);
    storage->accounts.save(customer);

    return QString();
}

const QVector<OrderItem>& PlaceOnlineOrderControl::getCart()
{
    return cart;
}

void PlaceOnlineOrderControl::addItem(OrderItem item)
{
    for (auto& cart_item : cart) {
        if (cart_item.getMenuItem() == item.getMenuItem()) {
            cart_item.setQuantity(cart_item.getQuantity() + item.getQuantity());
            return;
        }
    }

    cart.append(item);
}

void PlaceOnlineOrderControl::removeItem(int index)
{
    if (index < 0 || index >= cart.size())
        return;

    cart.removeAt(index);
}

void PlaceOnlineOrderControl::clearCart()
{
    cart.clear();
}
