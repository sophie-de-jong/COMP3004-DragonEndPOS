#ifndef ORDERITEM_H
#define ORDERITEM_H

#include <MenuItem.h>

class OrderItem
{
public:
    OrderItem(MenuItem* item, int quantity);

    MenuItem* getMenuItem() const;
    int getQuantity() const;
    void setQuantity(int quantity);
    double getPrice() const;

private:
    MenuItem* item;
    int quantity;
};

#endif // ORDERITEM_H
