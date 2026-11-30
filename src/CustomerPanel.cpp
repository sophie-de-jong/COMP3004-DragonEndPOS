#include "CustomerPanel.h"
#include "ui_CustomerPanel.h"

#include "CafeMenu.h"
#include "CustomerAccount.h"
#include "Order.h"
#include "MenuItem.h"

#include "PlaceOnlineOrderControl.h"
#include "ViewCafeMenuControl.h"
#include "ViewCustomerOnlineDashboardControl.h"
#include "CancelOnlineOrderControl.h"

#include <QMessageBox>
#include <QSignalBlocker>
#include <QStringList>

CustomerPanel::CustomerPanel(CustomerAccount* account, StorageManager* storage, QWidget *parent)
    : Panel(account, parent),
      customerUi(new Ui::CustomerPanel),
      menuControl(new ViewCafeMenuControl(storage)),
      dashboardControl(new ViewCustomerOnlineDashboardControl(storage, account)),
      orderControl(new PlaceOnlineOrderControl(storage)),
      cancelControl(new CancelOnlineOrderControl(storage))
{
    customerUi->setupUi(this);

    customerUi->quantitySpin->setRange(1, 20);
    customerUi->quantitySpin->setValue(1);
    customerUi->pointsSpin->setRange(0, 0);
    customerUi->creditSpin->setDecimals(2);
    customerUi->creditSpin->setRange(0.0, 0.0);

    connect(customerUi->addButton, &QPushButton::clicked,
            this, &CustomerPanel::addSelectedItem);
    connect(customerUi->removeButton, &QPushButton::clicked,
            this, &CustomerPanel::removeSelectedItem);
    connect(customerUi->placeOrderButton, &QPushButton::clicked,
            this, &CustomerPanel::placeOrder);
    connect(customerUi->updateContactButton, &QPushButton::clicked,
            this, &CustomerPanel::updateContact);
    connect(customerUi->cancelOrderButton, &QPushButton::clicked,
            this, &CustomerPanel::cancelCurrentOrder);

    connect(customerUi->pointsSpin,
            static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &CustomerPanel::updateTotals);
    connect(customerUi->creditSpin,
            static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &CustomerPanel::updateTotals);

    connect(customerUi->customerTabs, &QTabWidget::currentChanged,
            this, &CustomerPanel::refreshDashboard);

    // Initial population
    populateMenu();
    populateCartList();
    updateTotals();
    refreshDashboard();
}

CustomerPanel::~CustomerPanel()
{
    delete orderControl;
    delete dashboardControl;
    delete menuControl;
    delete customerUi;
    delete cancelControl;
}

void CustomerPanel::populateMenu()
{
    customerUi->menuCombo->clear();

    const QVector<MenuItem*>& items = menuControl->getMenuItems();

    if (items.isEmpty()) {
        customerUi->menuCombo->setEnabled(false);
        customerUi->addButton->setEnabled(false);
        QMessageBox::warning(this, "Menu Unavailable", "The cafe menu is empty.");
        return;
    }

    customerUi->menuCombo->setEnabled(true);
    customerUi->addButton->setEnabled(true);

    for (int i = 0; i < items.size(); ++i) {
        MenuItem* item = items[i];
        QString category;
        switch (item->getCategory()) {
        case MenuItem::Sandwich:     category = "Sandwich";      break;
        case MenuItem::HotBeverage:  category = "Hot Beverage";  break;
        case MenuItem::ColdBeverage: category = "Cold Beverage"; break;
        }

        const QString text = QString("[%1] %2 - $%3")
                                 .arg(category)
                                 .arg(item->getName())
                                 .arg(item->getPrice(), 0, 'f', 2);

        customerUi->menuCombo->addItem(text, i);
    }
}

void CustomerPanel::addSelectedItem()
{
    const QVector<MenuItem*>& items = menuControl->getMenuItems();

    const int index = customerUi->menuCombo->currentIndex();
    if (index < 0 || index >= items.size()) {
        QMessageBox::information(this, "No Item Selected", "Please choose a menu item first.");
        return;
    }

    MenuItem* item = items[index];
    const int quantity = customerUi->quantitySpin->value();

    OrderItem orderItem(item, quantity);
    orderControl->addItem(orderItem);

    populateCartList();
    updateTotals();
}

void CustomerPanel::removeSelectedItem()
{
    const int row = customerUi->cartList->currentRow();
    if (row < 0 || row >= orderControl->getCart().size()) {
        QMessageBox::information(this, "Nothing Selected", "Click an item in your order to select it, then Remove.");
        return;
    }

    orderControl->removeItem(row);
    populateCartList();
    updateTotals();
}

void CustomerPanel::populateCartList()
{
    customerUi->cartList->clear();
    for (const auto& item : orderControl->getCart()) {
        const QString text = QString("%1 x %2 - $%3")
                                 .arg(item.getQuantity())
                                 .arg(item.getMenuItem()->getName())
                                 .arg(item.getPrice(), 0, 'f', 2);
        customerUi->cartList->addItem(text);
    }
}

void CustomerPanel::updateTotals()
{
    double subtotal = 0.0;
    for (const auto& item : orderControl->getCart()) {
        subtotal += item.getPrice();
    }

    CustomerAccount* customer = dashboardControl->getCustomer();
    int requestedPoints = customerUi->pointsSpin->value();
    double requestedCredit = customerUi->creditSpin->value();

    auto summary = orderControl->calculateSummary(
        subtotal,
        customer->getLoyaltyPointsBalance(),
        customer->getAccountCreditBalance(),
        requestedPoints,
        requestedCredit
    );

    QSignalBlocker blockPoints(customerUi->pointsSpin);
    QSignalBlocker blockCredit(customerUi->creditSpin);

    customerUi->pointsSpin->setMaximum(qMax(0, summary.maxPointsAllowed));
    customerUi->creditSpin->setMaximum(summary.maxCreditAllowed);

    customerUi->subtotalValueLabel->setText(QString("$%1").arg(summary.subtotal, 0, 'f', 2));
    customerUi->taxValueLabel->setText(QString("$%1").arg(summary.tax, 0, 'f', 2));
    customerUi->finalValueLabel->setText(QString("$%1").arg(summary.finalPrice, 0, 'f', 2));
    customerUi->amountValueLabel->setText(QString("$%1").arg(summary.amountToPay, 0, 'f', 2));

    customerUi->pointsAvailableLabel->setText(
        QString("Loyalty Points (available: %1):").arg(customer->getLoyaltyPointsBalance()));
    customerUi->creditAvailableLabel->setText(
        QString("Account Credit (available: $%1):").arg(customer->getAccountCreditFloorBalance(), 0, 'f', 2));
}

void CustomerPanel::placeOrder()
{
    if (orderControl->getCart().isEmpty()) {
        QMessageBox::information(this, "Empty Order", "Add at least one item before placing an order.");
        return;
    }

    CustomerAccount* customer = dashboardControl->getCustomer();
    int pointsUsed = customerUi->pointsSpin->value();
    double creditUsed = customerUi->creditSpin->value();

    const QString error = orderControl->placeOrder(customer, pointsUsed, creditUsed);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Unable to Place Order", error);
        return;
    }

    Order* order = customer->getCurrentOrder();
    QMessageBox::information(
        this, "Order Placed",
        QString("Order #%1 has been placed.\nAmount charged: $%2")
            .arg(order->getOrderNumber())
            .arg(order->getAmountCharged(), 0, 'f', 2));

    orderControl->clearCart();
    populateCartList();
    updateTotals();
    refreshDashboard();
    customerUi->customerTabs->setCurrentWidget(customerUi->dashboardTab);
}

void CustomerPanel::refreshDashboard()
{
    CustomerAccount* customer = dashboardControl->getCustomer();

    customerUi->nameValueLabel->setText(customer->getName());
    customerUi->usernameValueLabel->setText(customer->getUsername());
    customerUi->loyaltyNumberValueLabel->setText(QString::number(customer->getId()));
    customerUi->pointsBalanceValueLabel->setText(QString("%1 pts").arg(customer->getLoyaltyPointsBalance()));
    customerUi->creditBalanceValueLabel->setText(QString("$%1").arg(customer->getAccountCreditBalance(), 0, 'f', 2));
    customerUi->emailEdit->setText(customer->getEmail());
    customerUi->addressEdit->setText(customer->getHomeAddress());

    Order* current = dashboardControl->getCurrentOrder();
    customerUi->cancelOrderButton->setEnabled(current != nullptr);

    if (!current) {
        customerUi->currentOrderText->setPlainText("You do not have a current order.");
    } else {
        QStringList lines;
        lines << QString("Order #%1 - %2 (%3)")
                     .arg(current->getOrderNumber())
                     .arg(current->getStatusText())
                     .arg(current->getTypeText());
        lines << QString("Placed: %1").arg(current->getPlacedAt().toString("yyyy-MM-dd:HH:mm"));
        lines << "Items:";
        for (const OrderItem& item : current->getItems())
            lines << QString("  %1 x %2").arg(item.getQuantity()).arg(item.getMenuItem()->getName());

        lines << QString("Subtotal: $%1").arg(current->getSubtotal(), 0, 'f', 2);
        lines << QString("Tax (15%): $%1").arg(current->getTax(), 0, 'f', 2);
        lines << QString("Final Price: $%1").arg(current->getFinalPrice(), 0, 'f', 2);
        lines << QString("Loyalty Points Used: %1").arg(current->getLoyaltyPointsUsed());
        lines << QString("Account Credit Used: $%1").arg(current->getAccountCreditUsed(), 0, 'f', 2);
        lines << QString("Amount Charged: $%1").arg(current->getAmountCharged(), 0, 'f', 2);
        lines << QString("Loyalty Points Earned: %1 (credited when order is completed)").arg(current->getLoyaltyPointsEarned());

        customerUi->currentOrderText->setPlainText(lines.join("\n"));
    }

    QVector<Order*> history = dashboardControl->getOrderHistory();
    const int count = qMin(5, history.size());
    QStringList historyLines;

    if (count == 0) {
        historyLines << "(No picked up or cancelled orders yet.)";
    }

    for (int i = 0; i < count; ++i) {
        Order* order = history[i];
        historyLines << QString("Order #%1  |  %2  |  %3  |  %4")
                            .arg(order->getOrderNumber())
                            .arg(order->getPlacedAt().toString("yyyy-MM-dd:HH:mm"))
                            .arg(order->getStatusText())
                            .arg(order->getTypeText());
        historyLines << QString("  Items: %1").arg(order->getItemsSummary());
        historyLines << QString("  Final: $%1   Points used: %2   Credit used: $%3   Points earned: %4")
                            .arg(order->getFinalPrice(), 0, 'f', 2)
                            .arg(order->getLoyaltyPointsUsed())
                            .arg(order->getAccountCreditUsed(), 0, 'f', 2)
                            .arg(order->getLoyaltyPointsEarned());
        if (order->getStatus() == Order::Cancelled) {
            historyLines << QString("  Cancelled: %1   Credit received: $%2")
                                .arg(order->getCancelledAt().toString("yyyy-MM-dd:HH:mm"))
                                .arg(order->getAmountCharged() + order->getAccountCreditUsed(), 0, 'f', 2);
        }
        historyLines << "";
    }
    customerUi->historyText->setPlainText(historyLines.join("\n"));
}

void CustomerPanel::cancelCurrentOrder()
{
    Order* order = dashboardControl->getCurrentOrder();
    if (!order) {
        QMessageBox::information(this, "No Current Order", "You do not have a current order to cancel.");
        refreshDashboard();
        return;
    }

    if (QMessageBox::question(this, "Cancel Order", QString("Are you sure you want to cancel order #%1?").arg(order->getOrderNumber())) != QMessageBox::Yes)
        return;

    int orderNumber = order->getOrderNumber();
    double creditReceived = order->getAmountCharged() + order->getAccountCreditUsed();

    const QString error = cancelControl->cancelOrder(dashboardControl->getCustomer());
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Unable to Cancel Order", error);
        refreshDashboard();
        return;
    }

    QMessageBox::information(
        this, "Order Cancelled",
        QString("Order #%1 has been cancelled.\nAccount credit received: $%2")
            .arg(orderNumber)
            .arg(creditReceived, 0, 'f', 2));

    updateTotals();
    refreshDashboard();
}


void CustomerPanel::updateContact()
{
    QString email = customerUi->emailEdit->text().trimmed();
    QString address = customerUi->addressEdit->text().trimmed();

    if (!dashboardControl->updateEmail(email)) {
        QMessageBox::warning(this, "Invalid Information", "Please enter a valid email address.");
        return;
    }
    if (!dashboardControl->updateAddress(address)) {
        QMessageBox::warning(this, "Invalid Information", "Please enter a valid home address.");
        return;
    }

    QMessageBox::information(this, "Contact Information Updated", "Your email address and home address have been updated.");
    refreshDashboard();
}

