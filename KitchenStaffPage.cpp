#include "KitchenStaffPage.h"
#include "ui_KitchenStaffPage.h"
#include <QMessageBox>
#include <QDebug>

KitchenStaffPage::KitchenStaffPage(KitchenStaffAccount* account, CafeMenu* cafe, QWidget *parent)
    : Page(account, parent),
      kitchenStaffUi(new Ui::KitchenStaffPage),
      orderQueue((cafe->getOrderQueue()))
{
    kitchenStaffUi->setupUi(this);

    connect(kitchenStaffUi->completeOrderButton, &QPushButton::clicked,
            this, &KitchenStaffPage::completeOrder);
    connect(kitchenStaffUi->toggleDetailsButton, &QPushButton::clicked,
            this, &KitchenStaffPage::toggleDetails);

    populateOrderQueue();
}

KitchenStaffPage::~KitchenStaffPage()
{
    delete kitchenStaffUi;
}

void KitchenStaffPage::toggleDetails(){
    const int row = kitchenStaffUi->orderQueueList->currentRow();
    if (row < 0 || row >= orderQueue->size()){
        populateOrderQueue();
        return;
    }
    populateOrderQueue();
    Order* order = orderQueue->get(row);

    QListWidgetItem* item = kitchenStaffUi->orderQueueList->item(row);
    item->setText(order->getIngredientSummary().join("\n"));
}

void KitchenStaffPage::completeOrder(){
    const int row = kitchenStaffUi->orderQueueList->currentRow();
    if (row < 0 || row >= orderQueue->size()){
        QMessageBox::information(this, "No Order Selected", "Select an order, then press Complete Order.");
        return;
    }
    Order* order = orderQueue->get(row);
    order->setStatus(Order::Status::Completed);
    order->getCustomer()->addOrderToHistory(order);
    order->getCustomer()->removeCurrentOrder();
    orderQueue->remove(order);

    populateOrderQueue();

}

void KitchenStaffPage::populateOrderQueue(){
    kitchenStaffUi->orderQueueList->clear();
    for (const auto& order : *orderQueue) {
        QStringList lines;
        lines << QString("Order #%1  |  %2  |  %3")
                     .arg(order->getOrderNumber())
                     .arg(order->getPlacedAt().toString("yyyy-MM-dd HH:mm"))
                     .arg(order->getStatusText());
        lines << QString("  Items: %1").arg(order->getItemsSummary());

        auto* item = new QListWidgetItem(lines.join("\n"));
        item->setData(Qt::UserRole, order->getOrderNumber());
        kitchenStaffUi->orderQueueList->addItem(item);
    }
}
