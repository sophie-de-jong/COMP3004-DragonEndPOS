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
        QMessageBox::information(this, "No Order Selected", "Select an order, then press Complete Order Pickup.");
        return;
    }
    viewOrderPickupControl->pickupOrder(row);
    populateOrderPickup();
}


void CashierPanel::populateOrderPickup(){
    cashierUi->pickupOrderList->clear();
    for (const auto& order : viewOrderPickupControl->getPickupOrderQueue()) {
        QStringList lines;
        lines << QString("Order #%1  |  %2  |  %3")
                     .arg(order->getOrderNumber())
                     .arg(order->getPlacedAt().toString("yyyy-MM-dd HH:mm"))
                     .arg(order->getStatusText());
        lines << QString("  Items: %1").arg(order->getItemsSummary());

        auto* item = new QListWidgetItem(lines.join("\n"));
        cashierUi->pickupOrderList->addItem(item);
    }
}
