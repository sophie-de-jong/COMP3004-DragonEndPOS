#ifndef ORDERQUEUE_H
#define ORDERQUEUE_H

#include <QQueue>

class Order;

// Entity/Storage class representing the FIFO kitchen preparation queue.
class OrderQueue
{
public:
    OrderQueue();

    void enqueue(Order* order);

    Order* dequeue();

    Order* get(int index) const;

    Order* peek() const;

    bool isEmpty() const;
    int size() const;

    void remove(Order* order);

    QQueue<Order*>::const_iterator begin() const { return queue.constBegin();}
    QQueue<Order*>::const_iterator end() const { return queue.constEnd();}

private:
    QQueue<Order*> queue;
};

#endif // ORDERQUEUE_H
