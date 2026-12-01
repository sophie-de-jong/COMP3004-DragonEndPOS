#ifndef ORDERREPOSITORY_H
#define ORDERREPOSITORY_H

#include "OrderQueue.h"

class OrderRepository
{
public:
    OrderRepository();
    
    OrderQueue getQueue();
    QVector<Order*> getHistory(int customerId);
    Order* getCurrentOrder(int customerId);
    OrderQueue getAllCompletedOrder();
    bool remove(Order* order);
    bool add(Order* order);
    bool update(Order* order);

private:
    Order* buildOrder(int orderId);
};

#endif // ORDERREPOSITORY_H
