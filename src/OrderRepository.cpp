#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QSqlRecord>
#include <QDebug>

#include "OrderRepository.h"
#include "MenuItemRepository.h"
#include "Order.h"
#include "CustomerAccount.h"

OrderRepository::OrderRepository()
{
}

OrderQueue OrderRepository::getQueue()
{
    OrderQueue queue;
    QSqlQuery query;
    query.prepare("SELECT order_id FROM order_queue ORDER BY order_id ASC");

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return queue;
    }

    while (query.next()) {
        int orderId = query.value("order_id").toInt();
        Order* order = buildOrder(orderId);
        if (order) queue.enqueue(order);
    }

    return queue;
}

QVector<Order*> OrderRepository::getHistory(int customerId)
{
    QVector<Order*> history;
    QSqlQuery query;
    query.prepare("SELECT order_id FROM orders WHERE customer_id = :customer_id AND status IN ('Picked Up', 'Cancelled') ORDER BY timestamp DESC");
    query.prepare("SELECT order_id FROM orders WHERE customer_id = :customer_id ORDER BY timestamp DESC");
    query.bindValue(":customer_id", customerId);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return history;
    }

    while (query.next()) {
        int orderId = query.value("order_id").toInt();
        Order* order = buildOrder(orderId);
        if (order) history.append(order);
    }

    return history;
}

Order* OrderRepository::getCurrentOrder(int customerId)
{
    QSqlQuery query;
    query.prepare("SELECT order_id FROM orders WHERE customer_id = :customer_id AND status IN ('In Progress', 'Completed')");
    query.bindValue(":customer_id", customerId);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return nullptr;
    }

    if (!query.next())
        return nullptr;

    return buildOrder(query.value("order_id").toInt());
}

OrderQueue OrderRepository::getAllCompletedOrder()
{
    OrderQueue queue;
    QSqlQuery query;
    query.prepare("SELECT order_id FROM orders WHERE status IN ('Completed') ORDER BY timestamp ASC");

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return queue;
    }

    while (query.next()) {
        int orderId = query.value("order_id").toInt();
        Order* order = buildOrder(orderId);
        if (order) queue.enqueue(order);
    }

    return queue;
}

Order* OrderRepository::buildOrder(int orderId)
{
    QSqlQuery orderQuery;
    orderQuery.prepare("SELECT * FROM orders WHERE order_id = :id");
    orderQuery.bindValue(":id", orderId);

    if (!orderQuery.exec() || !orderQuery.next()) {
        qDebug() << orderQuery.lastError().text();
        return nullptr;
    }

    int customerId = orderQuery.value("customer_id").toInt();
    int loyaltyPointsUsed = orderQuery.value("loyalty_points_used").toInt();
    double accountCreditUsed = orderQuery.value("account_credit_used").toDouble();

    QString placedAt = orderQuery.value("timestamp").toString();
    QString finishedAt = orderQuery.value("finished_at").toString();
    QString statusString = orderQuery.value("status").toString();
    QString typeString = orderQuery.value("type").toString();

    Order::Status status;
    if (statusString == "In Progress")
        status = Order::Status::InProgress;
    else if (statusString == "Completed")
        status = Order::Status::Completed;
    else if (statusString == "Picked Up")
        status = Order::Status::PickedUp;
    else if (statusString == "Cancelled")
        status = Order::Status::Cancelled;
    else
        return nullptr;

    Order::Type type;
    if (typeString == "Online")
        type = Order::Type::Online;
    else if (typeString == "In Person")
        type = Order::Type::InPerson;
    else
        return nullptr;

    Order* order = new Order(customerId, type, QDateTime::fromString(placedAt, Qt::ISODate));
    order->setOrderNumber(orderId);
    order->setStatus(status);
    order->setFinishedAt(QDateTime::fromString(finishedAt, Qt::ISODate));


    QSqlQuery itemQuery;
    itemQuery.prepare("SELECT menu_item_id, quantity, price FROM order_items WHERE order_id = :id");
    itemQuery.bindValue(":id", orderId);

    if (!itemQuery.exec()) {
        qDebug() << itemQuery.lastError().text();
        delete order;
        return nullptr;
    }

    MenuItemRepository menuItems;

    while (itemQuery.next()) {
        int menuItemId = itemQuery.value("menu_item_id").toInt();
        int quantity = itemQuery.value("quantity").toInt();
        double price = itemQuery.value("price").toDouble();

        MenuItem* menuItem = menuItems.get(menuItemId);
        menuItem->setPrice(price);

        if (menuItem)
            order->addItem(OrderItem(menuItem, quantity));
    }

    order->applyPayment(loyaltyPointsUsed, accountCreditUsed);
        if (status == Order::Status::Cancelled)
            order->setLoyaltyPointsEarned(0);

    return order;
}

bool OrderRepository::remove(Order* order)
{
    QSqlQuery query;
    query.prepare("DELETE FROM order_queue WHERE order_id = :id");
    query.bindValue(":id", order->getOrderNumber());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}

bool OrderRepository::add(Order* order)
{
    QSqlDatabase::database().transaction();
    QSqlQuery orderQuery;
    orderQuery.prepare("INSERT INTO orders (customer_id, type, status, timestamp, loyalty_points_used, account_credit_used) VALUES (:customer_id, :type, :status, :timestamp, :loyalty_points_used, :account_credit_used)");
    orderQuery.bindValue(":customer_id", order->getCustomerId());
    orderQuery.bindValue(":type", order->getTypeText());
    orderQuery.bindValue(":status", order->getStatusText());
    orderQuery.bindValue(":timestamp", order->getPlacedAt().toString(Qt::ISODate));
    orderQuery.bindValue(":loyalty_points_used", order->getLoyaltyPointsUsed());
    orderQuery.bindValue(":account_credit_used", order->getAccountCreditUsed());

    if (!orderQuery.exec()) {
        qDebug() << orderQuery.lastError().text();
        QSqlDatabase::database().rollback();
        return false;
    }

    int orderId = orderQuery.lastInsertId().toInt();
    order->setOrderNumber(orderId);

    QSqlQuery itemQuery;
    itemQuery.prepare("INSERT INTO order_items (order_id, menu_item_id, quantity, price) VALUES (:order_id, :menu_item_id, :quantity, :price)");

    for (const OrderItem& item : order->getItems()) {
        itemQuery.bindValue(":order_id", orderId);
        itemQuery.bindValue(":menu_item_id", item.getMenuItem()->getId());
        itemQuery.bindValue(":quantity", item.getQuantity());
        itemQuery.bindValue(":price", item.getMenuItem()->getPrice());
        if (!itemQuery.exec()) {
            qDebug() << itemQuery.lastError().text();
            QSqlDatabase::database().rollback();
            return false;
        }
    }

    QSqlQuery queueQuery;
    queueQuery.prepare("INSERT INTO order_queue (order_id) VALUES (:order_id)");
    queueQuery.bindValue(":order_id", orderId);

    if (!queueQuery.exec()) {
        qDebug() << queueQuery.lastError().text();
        QSqlDatabase::database().rollback();
        return false;
    }

    return QSqlDatabase::database().commit();
}

bool OrderRepository::update(Order* order)
{
    QSqlQuery query;
    query.prepare("UPDATE orders SET status = :status, finished_at = :finished_at WHERE order_id = :id");
    query.bindValue(":status", order->getStatusText());
    query.bindValue(":finished_at", order->getFinishedAt().toString(Qt::ISODate));
    query.bindValue(":id", order->getOrderNumber());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() > 0;
}
