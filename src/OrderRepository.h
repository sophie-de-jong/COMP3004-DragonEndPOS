#ifndef ORDERREPOSITORY_H
#define ORDERREPOSITORY_H

#include "OrderQueue.h"

class OrderRepository
{
public:
    OrderRepository();
    
    OrderQueue getQueue();
    QVector<Order*> getHistory(int customerId);
    bool remove(Order* order);
    bool add(Order* order);

private:
    Order* buildOrder(int orderId);
};

#endif // ORDERREPOSITORY_H
