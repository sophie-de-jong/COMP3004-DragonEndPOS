#ifndef PLACEONLINEORDERCONTROL_H
#define PLACEONLINEORDERCONTROL_H

#include <QString>
#include <QVector>
#include <QPair>
#include "MenuItem.h"
#include "StorageManager.h"

class CafeMenu;
class CustomerAccount;

class PlaceOnlineOrderControl
{
public:
    explicit PlaceOnlineOrderControl(StorageManager* storage);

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
    QString placeOrder(CustomerAccount* customer, int pointsUsed, double creditUsed);
    const QVector<QPair<MenuItem*, int>>& getCart();
    void addItem(MenuItem* item, int quantity);
    void removeItem(int index);
    void clearCart();

private:
    StorageManager* storage;
    QVector<QPair<MenuItem*, int>> cart;
};

#endif // PLACEONLINEORDERCONTROL_H
