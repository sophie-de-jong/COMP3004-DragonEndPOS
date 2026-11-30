#include "Order.h"
#include <QStringList>

constexpr double Order::TaxRate;
constexpr double Order::MaxLoyaltyCoverage;
constexpr double Order::DollarsPerLoyaltyPt;

Order::Order(
             int customerId,
             Type type,
             const QDateTime& placedAt)
    :
      orderNumber(0),
      customerId(customerId),
      type(type),
      status(InProgress),
      placedAt(placedAt),
      loyaltyPointsUsed(0),
      accountCreditUsed(0.0),
      amountCharged(0.0),
      loyaltyPointsEarned(0)
{
}

int Order::getOrderNumber() const
{
    return orderNumber;
}

void Order::setOrderNumber(int orderNum)
{
    this->orderNumber = orderNum;
}

int Order::getCustomerId() const
{
    return customerId;
}

Order::Type Order::getType() const
{
    return type;
}

Order::Status Order::getStatus() const
{
    return status;
}

void Order::setStatus(Status status)
{
    this->status = status;
}

const QDateTime& Order::getPlacedAt() const
{
    return placedAt;
}

const QDateTime& Order::getCancelledAt() const
{
    return cancelledAt;
}

void Order::setCancelledAt(const QDateTime& cancelledAt)
{
    this->cancelledAt = cancelledAt;
}

void Order::addItem(OrderItem orderItem)
{
    items.append(orderItem);
}

const QVector<OrderItem>& Order::getItems() const
{
    return items;
}

double Order::getSubtotal() const
{
    double subtotal = 0.0;
    for (const OrderItem& item : items)
        subtotal += item.getPrice();
    return subtotal;
}

double Order::getTax() const
{
    return getSubtotal() * TaxRate;
}

double Order::getFinalPrice() const
{
    return getSubtotal() + getTax();
}

int Order::getLoyaltyPointsUsed() const
{
    return loyaltyPointsUsed;
}

double Order::getAccountCreditUsed() const
{
    return accountCreditUsed;
}

double Order::getAmountCharged() const
{
    return amountCharged;
}

int Order::getLoyaltyPointsEarned() const
{
    return loyaltyPointsEarned;
}

void Order::setLoyaltyPointsEarned(int points)
{
    loyaltyPointsEarned = points;
}


void Order::applyPayment(int pointsUsed, double creditUsed)
{
    loyaltyPointsUsed = pointsUsed;
    accountCreditUsed = creditUsed;

    amountCharged = getFinalPrice() - pointsUsed - creditUsed;
    if (amountCharged < 0.0)
        amountCharged = 0.0;

    if (pointsUsed > 0)
        return;

    loyaltyPointsEarned = static_cast<int>(std::floor(amountCharged / DollarsPerLoyaltyPt));
}

QString Order::getStatusText() const
{
    switch (status) {
    case InProgress: return "In Progress";
    case Completed:  return "Completed";
    case PickedUp:   return "Picked Up";
    case Cancelled:  return "Cancelled";
    }
    return "Unknown";
}

QString Order::getTypeText() const
{
    return type == Online ? "Online" : "In Person";
}

QString Order::getItemsSummary() const
{
    QStringList parts;
    for (const OrderItem& item : items)
        parts << QString("%1 x %2").arg(item.getQuantity()).arg(item.getMenuItem()->getName());
    return parts.join(", ");
}

QStringList Order::getIngredientSummary() const{

    QStringList lines;
    lines << QString("Order #%1  |  %2  |  %3")
                 .arg(getOrderNumber())
                 .arg(getPlacedAt().toString("yyyy-MM-dd HH:mm"))
                 .arg(getStatusText());
    for (const OrderItem& item : items){
        lines << QString("\n%1 x %2").arg(item.getQuantity()).arg(item.getMenuItem()->getName());
        for (const Ingredient& ingredient: item.getMenuItem()->getRecipe()){
            lines << QString("      - %1: %2").arg(ingredient.getName()).arg(ingredient.getQuantity());

        }
    }
    return lines;
}

int Order::maxRedeemablePoints(double subtotal, int availablePoints)
{
    const int byRule = static_cast<int>(std::floor(subtotal * MaxLoyaltyCoverage + 1e-9));
    return qMin(availablePoints, qMax(0, byRule));
}
