#include "CafeMenu.h"

#include <QDate>
#include <QTime>
#include <cmath>

CafeMenu::CafeMenu()
    : nextOrderNumber(1001)
{
}

CafeMenu::~CafeMenu()
{
    for (Order* order : orders)
        delete order;
    orders.clear();

    for (MenuItem* item : menuItems)
        delete item;
    menuItems.clear();
}

const QVector<MenuItem*>& CafeMenu::getMenuItems() const
{
    return menuItems;
}

MenuItem* CafeMenu::getMenuItem(const QString& name) const
{
    for (MenuItem* item : menuItems) {
        if (item->getName() == name)
            return item;
    }
    return nullptr;
}

void CafeMenu::addMenuItem(MenuItem *menuItem)
{
    menuItems.append(menuItem);
}

Order* CafeMenu::createOrder(CustomerAccount* customer,
                             Order::Type type,
                             const QDateTime& placedAt)
{
    Order* order = new Order(nextOrderNumber++, customer, type, placedAt);
    orders.append(order);
    return order;
}
