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
    summary.subtotal = subtotal;
    summary.tax = subtotal * Order::TaxRate;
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
    if (customer->getCurrentOrder()) return "Only one order can be placed at a time";
    if (cart.isEmpty()) return "Your order is empty.";

    double subtotal = 0.0;
    for (const auto& entry : cart) {
        if (!entry.first || entry.second <= 0) return "The order contains an invalid item.";
        subtotal += entry.first->getPrice() * entry.second;
    }

    //validate the numbers passed from the UI
    OrderSummary summary = calculateSummary(subtotal, customer->getLoyaltyPointsBalance(), customer->getAccountCreditBalance(), pointsUsed, creditUsed);

    if (pointsUsed > summary.maxPointsAllowed) return "Invalid loyalty points amount.";
    if (creditUsed > summary.maxCreditAllowed + 1e-9) return "Invalid account credit amount.";

    Order* order = storage->getCafeMenu().createOrder(customer, Order::Online, QDateTime::currentDateTime());
    for (const auto& entry : cart) order->addItem(entry.first, entry.second);

    order->applyPayment(pointsUsed, creditUsed);

    customer->deductLoyaltyPoints(pointsUsed);
    customer->deductAccountCredit(creditUsed);
    customer->setCurrentOrder(order);
    storage->getOrderQueue().enqueue(order);

    return QString();
}

const QVector<QPair<MenuItem*, int>>& PlaceOnlineOrderControl::getCart()
{
    return cart;
}

void PlaceOnlineOrderControl::addItem(MenuItem* item, int quantity)
{
    if (!item || quantity <= 0)
        return;

    for (auto& entry : cart) {
        if (entry.first == item) {
            entry.second += quantity;
            return;
        }
    }

    cart.append(qMakePair(item, quantity));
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
