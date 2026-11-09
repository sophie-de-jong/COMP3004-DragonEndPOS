#include "OrderControl.h"

#include "CafeMenu.h"
#include "CustomerAccount.h"
#include "Order.h"
#include "MenuItem.h"

#include <QDateTime>
#include <cmath>

OrderControl::OrderControl(CafeMenu* cafe)
    : cafe(cafe)
{
}

QString OrderControl::placeOrder(CustomerAccount* customer,
                                 const QVector<QPair<MenuItem*, int>>& items,
                                 int pointsUsed,
                                 double creditUsed)
{
    if (!customer)
        return "No customer is logged in.";

    if (customer->getCurrentOrder())
        return "Only one order can be placed at a time";

    if (items.isEmpty())
        return "Your order is empty. Add at least one item before placing an order.";

    double subtotal = 0.0;
    for (const auto& entry : items) {
        if (!entry.first || entry.second <= 0)
            return "The order contains an invalid item.";
        subtotal += entry.first->getPrice() * entry.second;
    }

    const double tax = subtotal * Order::TaxRate;
    const double finalPrice = subtotal + tax;

    const int maxPoints = Order::maxRedeemablePoints(subtotal,
                                                     customer->getLoyaltyPointsBalance());
    if (pointsUsed < 0 || pointsUsed > maxPoints) {
        return QString("Loyalty points must be between 0 and %1.")
            .arg(maxPoints);
    }

    const double remainingAfterPoints = finalPrice - pointsUsed;
    const double maxCredit = qMin(customer->getAccountCreditBalance(),
                                  remainingAfterPoints);
    if (creditUsed < 0.0 || creditUsed > maxCredit + 1e-9) {
        return QString("Account credit must be between $0.00 and $%1.")
            .arg(qMax(0.0, maxCredit), 0, 'f', 2);
    }

    Order* order = cafe->createOrder(customer,
                                     Order::Online,
                                     QDateTime::currentDateTime());

    for (const auto& entry : items)
        order->addItem(entry.first, entry.second);

    order->applyPayment(pointsUsed, creditUsed);

    customer->deductLoyaltyPoints(pointsUsed);
    customer->deductAccountCredit(creditUsed);
    customer->setCurrentOrder(order);

    // Once paid, the order enters the kitchen preparation queue as In Progress.
    cafe->getKitchenQueue().enqueue(order);

    return QString();
}
