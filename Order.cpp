#include "Order.h"
#include <QStringList>

constexpr double Order::TaxRate;
constexpr double Order::MaxLoyaltyCoverage;
constexpr double Order::DollarsPerLoyaltyPt;

double Order::OrderItem::lineTotal() const
{
    return menuItem->getPrice() * quantity;
}

Order::Order(int orderNumber,
             CustomerAccount* customer,
             Type type,
             const QDateTime& placedAt)
    : orderNumber(orderNumber),
      customer(customer),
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

CustomerAccount* Order::getCustomer() const
{
    return customer;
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

void Order::addItem(MenuItem* menuItem, int quantity)
{
    if (menuItem && quantity > 0)
        items.append(OrderItem{ menuItem, quantity });
}

const QVector<Order::OrderItem>& Order::getItems() const
{
    return items;
}

double Order::getSubtotal() const
{
    double subtotal = 0.0;
    for (const OrderItem& item : items)
        subtotal += item.lineTotal();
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

    loyaltyPointsEarned = calculateEarnedPoints(amountCharged, pointsUsed);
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
        parts << QString("%1 x %2").arg(item.quantity).arg(item.menuItem->getName());
    return parts.join(", ");
}

QStringList Order::getIngredientSummary() const{

    QStringList lines;
    lines << QString("Order #%1  |  %2  |  %3")
                 .arg(getOrderNumber())
                 .arg(getPlacedAt().toString("yyyy-MM-dd HH:mm"))
                 .arg(getStatusText());
    for (const OrderItem& item : items){
        lines << QString("\n%1 x %2").arg(item.quantity).arg(item.menuItem->getName());
        for (const MenuItem::RecipeEntry recipe: item.menuItem->getRecipe()){
            lines << QString("      - %1: %2").arg(recipe.ingredient->getName()).arg(recipe.quantity);

        }
    }
    return lines;
}

int Order::maxRedeemablePoints(double subtotal, int availablePoints)
{
    const int byRule = static_cast<int>(std::floor(subtotal * MaxLoyaltyCoverage + 1e-9));
    return qMin(availablePoints, qMax(0, byRule));
}

int Order::calculateEarnedPoints(double amountCharged, int pointsUsed)
{
    if (pointsUsed > 0)
        return 0;
    return static_cast<int>(std::floor(amountCharged / DollarsPerLoyaltyPt + 1e-9));
}
