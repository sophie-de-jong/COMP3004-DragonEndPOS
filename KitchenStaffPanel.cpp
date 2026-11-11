#include "KitchenStaffPanel.h"
#include "ui_KitchenStaffPanel.h"
#include <QMessageBox>

KitchenStaffPanel::KitchenStaffPanel(KitchenStaffAccount* account, StorageManager* storage, QWidget *parent)
    : Panel(account, parent),
      kitchenStaffUi(new Ui::KitchenStaffPanel),
      storage(storage)
{
    kitchenStaffUi->setupUi(this);

    connect(kitchenStaffUi->completeOrderButton, &QPushButton::clicked,
            this, &KitchenStaffPanel::completeOrder);
    connect(kitchenStaffUi->showOrderDetailsButton, &QPushButton::clicked,
            this, &KitchenStaffPanel::viewOrderDetails);

    populateOrderQueue();
}

KitchenStaffPanel::~KitchenStaffPanel()
{
    delete kitchenStaffUi;
}

void KitchenStaffPanel::viewOrderDetails(){
    const int row = kitchenStaffUi->orderQueueList->currentRow();
    if (row < 0 || row >= storage->getOrderQueue().size()){
        populateOrderQueue();
        return;
    }
    populateOrderQueue();
    Order* order = storage->getOrderQueue().get(row);
    QMessageBox::information(this, "Order Details", order->getIngredientSummary().join("\n"));
}

void KitchenStaffPanel::completeOrder(){
    const int row = kitchenStaffUi->orderQueueList->currentRow();
    if (row < 0 || row >= storage->getOrderQueue().size()){
        QMessageBox::information(this, "No Order Selected", "Select an order, then press Complete Order.");
        return;
    }
    Order* order = storage->getOrderQueue().get(row);
    order->setStatus(Order::Status::Completed);
    order->getCustomer()->addOrderToHistory(order);
    order->getCustomer()->removeCurrentOrder();
    storage->getOrderQueue().remove(order);

    populateOrderQueue();

}

void KitchenStaffPanel::populateOrderQueue(){
    kitchenStaffUi->orderQueueList->clear();
    for (const auto& order : storage->getOrderQueue()) {
        QStringList lines;
        lines << QString("Order #%1  |  %2  |  %3")
                     .arg(order->getOrderNumber())
                     .arg(order->getPlacedAt().toString("yyyy-MM-dd HH:mm"))
                     .arg(order->getStatusText());
        lines << QString("  Items: %1").arg(order->getItemsSummary());

        auto* item = new QListWidgetItem(lines.join("\n"));
        kitchenStaffUi->orderQueueList->addItem(item);
    }
}
