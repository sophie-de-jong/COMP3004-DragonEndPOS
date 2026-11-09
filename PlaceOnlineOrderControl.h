#ifndef PLACEONLINEORDERCONTROL_H
#define PLACEONLINEORDERCONTROL_H

#include <QString>
#include <QVector>
#include <QPair>
#include "MenuItem.h"

class CafeMenu;
class CustomerAccount;

class PlaceOnlineOrderControl
{
public:
    explicit PlaceOnlineOrderControl(CafeMenu* cafe);

    //business logic for calculating the totals
    struct OrderSummary {
        double subtotal;
        double tax;
        double finalPrice;
        int maxPointsAllowed;
        double maxCreditAllowed;
        double amountToPay;
    };

    OrderSummary calculateSummary(double subtotal, int availablePoints, double availableCredit, int requestedPoints, double requestedCredit);

    //business logic for placing the order
    QString placeOrder(CustomerAccount* customer,
                       const QVector<QPair<MenuItem*, int>>& items,
                       int pointsUsed,
                       double creditUsed);

private:
    CafeMenu* cafe;
};

#endif // PLACEONLINEORDERCONTROL_H
