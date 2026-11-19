#ifndef ORDER_H
#define ORDER_H

#include <QString>
#include <QStringList>
#include <QVector>
#include <QDateTime>
#include <QtGlobal>
#include <cmath>
#include "MenuItem.h"
#include "CustomerAccount.h"

class Order
{
public:
    enum Status { InProgress, Completed, PickedUp, Cancelled };
    enum Type   { Online, InPerson };

    struct OrderItem
    {
        MenuItem* menuItem;
        int quantity;

        double lineTotal() const;
    };

    static constexpr double TaxRate             = 0.15;
    static constexpr double MaxLoyaltyCoverage  = 0.5;
    static constexpr double DollarsPerLoyaltyPt = 3.0;

    Order(int orderNumber,
          CustomerAccount* customer,
          Type type,
          const QDateTime& placedAt);

    int getOrderNumber() const;
    CustomerAccount* getCustomer() const;
    Type getType() const;
    Status getStatus() const;
    void setStatus(Status status);
    const QDateTime& getPlacedAt() const;

    void addItem(MenuItem* menuItem, int quantity);
    const QVector<OrderItem>& getItems() const;

    double getSubtotal() const;
    double getTax() const;
    double getFinalPrice() const;

    int getLoyaltyPointsUsed() const;
    double getAccountCreditUsed() const;
    double getAmountCharged() const;
    int getLoyaltyPointsEarned() const;
    void setLoyaltyPointsEarned(int points);

    void applyPayment(int loyaltyPointsUsed, double accountCreditUsed);

    QString getStatusText() const;
    QString getTypeText() const;
    QString getItemsSummary() const;
    QStringList getIngredientSummary() const;

    static int maxRedeemablePoints(double subtotal, int availablePoints);
    static int calculateEarnedPoints(double amountCharged, int pointsUsed);

private:
    int orderNumber;
    CustomerAccount* customer;
    Type type;
    Status status;
    QDateTime placedAt;
    QVector<OrderItem> items;

    int loyaltyPointsUsed;
    double accountCreditUsed;
    double amountCharged;
    int loyaltyPointsEarned;
};

#endif // ORDER_H
