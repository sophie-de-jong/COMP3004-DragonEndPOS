#include "CashierPanel.h"
#include "ui_CashierPanel.h"
#include <QMessageBox>

CashierPanel::CashierPanel(CashierAccount* account, StorageManager* storage, QWidget *parent)
    : Panel(account, parent),
      cashierUi(new Ui::CashierPanel),
      viewOrderPickupControl(new ViewOrderPickupControl(storage))
{
    cashierUi->setupUi(this);

    connect(cashierUi->pickupOrderButton, &QPushButton::clicked,
            this, &CashierPanel::pickupOrder);

    populateOrderPickup();
}

CashierPanel::~CashierPanel()
{
    delete cashierUi;
    delete viewOrderPickupControl;
}

void CashierPanel::pickupOrder(){
    const int row = cashierUi->pickupOrderList->currentRow();
    if (viewOrderPickupControl->boundsCheckOrderQueue(row)){
        QMessageBox::information(this, "No Order Selected", "Select an order, then press Complete Order Pick Up.");
        return;
    }
    const QString error = viewOrderPickupControl->pickupOrder(row);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Unable to pick up Order", error);
    }

    populateOrderPickup();
}


void CashierPanel::populateOrderPickup(){
    cashierUi->pickupOrderList->clear();
    for (const auto& order : viewOrderPickupControl->getPickupOrderQueue()) {
        QStringList lines;
        lines << QString("Order #%1 - %2")
                     .arg(order->getOrderNumber())
                     .arg(order->getStatusText());
        lines << QString("Customer: %1").arg(viewOrderPickupControl->getCustomerName(order->getCustomerId()));
        lines << QString("Placed: %1").arg(order->getPlacedAt().toString("yyyy-MM-dd HH:mm"));
        lines << QString("Items:");
        for (const OrderItem& item : order->getItems())
            lines << QString("  %1 x %2").arg(item.getQuantity()).arg(item.getMenuItem()->getName());

        auto* item = new QListWidgetItem(lines.join("\n"));
        cashierUi->pickupOrderList->addItem(item);
    }
}
