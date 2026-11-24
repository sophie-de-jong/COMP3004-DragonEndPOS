#include "OrderItem.h"

OrderItem::OrderItem(MenuItem* menuItem, int quantity)
    : item(menuItem), quantity(quantity)
{
}

MenuItem* OrderItem::getMenuItem() const
{
    return item;
}

int OrderItem::getQuantity() const
{
    return quantity;
}

void OrderItem::setQuantity(int quantity)
{
    this->quantity = quantity;
}

double OrderItem::getPrice() const
{
    return item->getPrice() * quantity;
}
