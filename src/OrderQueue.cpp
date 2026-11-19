#include "OrderQueue.h"

OrderQueue::OrderQueue()
{
}

void OrderQueue::enqueue(Order* order)
{
    if (order) {
        queue.enqueue(order);
    }
}

Order* OrderQueue::dequeue()
{
    return queue.isEmpty() ? nullptr : queue.dequeue();
}

Order* OrderQueue::get(int index) const
{
    return queue.value(index, nullptr);
}

Order* OrderQueue::peek() const
{
    return queue.isEmpty() ? nullptr : queue.head();
}

bool OrderQueue::isEmpty() const
{
    return queue.isEmpty();
}

int OrderQueue::size() const
{
    return queue.size();
}

void OrderQueue::remove(Order* order)
{
    queue.removeAll(order);
}
