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
#include "OrderItem.h"

class Order
{
public:
    enum Status { InProgress, Completed, PickedUp, Cancelled };
    enum Type   { Online, InPerson };

    static constexpr double TaxRate             = 0.15;
    static constexpr double MaxLoyaltyCoverage  = 0.5;
    static constexpr double DollarsPerLoyaltyPt = 3.0;

    Order(int customerId, Type type, const QDateTime& placedAt);

    int getOrderNumber() const;
    void setOrderNumber(int orderNum);
    int getCustomerId() const;
    Type getType() const;
    Status getStatus() const;
    void setStatus(Status status);
    const QDateTime& getPlacedAt() const;
    const QDateTime& getCancelledAt() const;
    void setCancelledAt(const QDateTime& cancelledAt);

    void addItem(OrderItem orderItem);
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

private:
    int orderNumber;
    int customerId;
    Type type;
    Status status;
    QDateTime placedAt;
    QDateTime cancelledAt;
    QVector<OrderItem> items;

    int loyaltyPointsUsed;
    double accountCreditUsed;
    double amountCharged;
    int loyaltyPointsEarned;
};

#endif // ORDER_H
