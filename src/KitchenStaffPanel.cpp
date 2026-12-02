#include "KitchenStaffPanel.h"
#include "ui_KitchenStaffPanel.h"
#include <QMessageBox>

KitchenStaffPanel::KitchenStaffPanel(KitchenStaffAccount* account, StorageManager* storage, QWidget *parent)
    : Panel(account, parent),
      kitchenStaffUi(new Ui::KitchenStaffPanel),
      viewOrderQueueControl(new ViewOrderQueueControl(storage))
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
    delete viewOrderQueueControl;
}

void KitchenStaffPanel::viewOrderDetails(){
    const int row = kitchenStaffUi->orderQueueList->currentRow();
    if (viewOrderQueueControl->boundsCheckOrderQueue(row)){
        populateOrderQueue();
        return;
    }
    populateOrderQueue();
    QMessageBox::information(this, "Order Details", viewOrderQueueControl->getOrderSummary(row));
}

void KitchenStaffPanel::completeOrder(){
    const int row = kitchenStaffUi->orderQueueList->currentRow();
    if (viewOrderQueueControl->boundsCheckOrderQueue(row)){
        QMessageBox::information(this, "No Order Selected", "Select an order, then press Complete Order.");
        return;
    }
    const QString error = viewOrderQueueControl->completeOrder(row);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Unable to Complete Order", error);
    }
    populateOrderQueue();
}

void KitchenStaffPanel::populateOrderQueue(){
    kitchenStaffUi->orderQueueList->clear();
    for (const auto& order : viewOrderQueueControl->getOrderQueue()) {
        QStringList lines;
        lines << QString("Order #%1 - %2")
                     .arg(order->getOrderNumber())
                     .arg(order->getStatusText());
        lines << QString("Customer: %1").arg(viewOrderQueueControl->getCustomerName(order->getCustomerId()));
        lines << QString("Placed: %1").arg(order->getPlacedAt().toString("yyyy-MM-dd HH:mm"));
        lines << QString("Items:");
        for (const OrderItem& item : order->getItems())
            lines << QString("  %1 x %2").arg(item.getQuantity()).arg(item.getMenuItem()->getName());

        auto* item = new QListWidgetItem(lines.join("\n"));
        kitchenStaffUi->orderQueueList->addItem(item);
    }
}
