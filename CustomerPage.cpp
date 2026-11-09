#include "CustomerPage.h"
#include "ui_CustomerPage.h"

#include "CafeMenu.h"
#include "CustomerAccount.h"
#include "Order.h"
#include "MenuItem.h"

// Include the Controls
#include "PlaceOnlineOrderControl.h"
#include "ViewCafeMenuControl.h"
#include "ViewCustomerOnlineDashboardControl.h"

#include <QMessageBox>
#include <QSignalBlocker>
#include <QStringList>

CustomerPage::CustomerPage(CustomerAccount* account, CafeMenu* cafe, QWidget *parent)
    : Page(account, parent),
      customerUi(new Ui::CustomerPage),
      menuControl(new ViewCafeMenuControl(cafe)),
      dashboardControl(new ViewCustomerOnlineDashboardControl(account)),
      orderControl(new PlaceOnlineOrderControl(cafe))
{
    customerUi->setupUi(this);

    // Configure basic widget ranges (UI-specific setup)
    customerUi->quantitySpin->setRange(1, 20);
    customerUi->quantitySpin->setValue(1);
    customerUi->pointsSpin->setRange(0, 0);
    customerUi->creditSpin->setDecimals(2);
    customerUi->creditSpin->setRange(0.0, 0.0);

    // Connect UI signals to Boundary slots
    connect(customerUi->addButton, &QPushButton::clicked,
            this, &CustomerPage::addSelectedItem);
    connect(customerUi->removeButton, &QPushButton::clicked,
            this, &CustomerPage::removeSelectedItem);
    connect(customerUi->placeOrderButton, &QPushButton::clicked,
            this, &CustomerPage::placeOrder);
    connect(customerUi->updateContactButton, &QPushButton::clicked,
            this, &CustomerPage::updateContact);

    connect(customerUi->pointsSpin,
            static_cast<void (QSpinBox::*)(int)>(&QSpinBox::valueChanged),
            this, &CustomerPage::updateTotals);
    connect(customerUi->creditSpin,
            static_cast<void (QDoubleSpinBox::*)(double)>(&QDoubleSpinBox::valueChanged),
            this, &CustomerPage::updateTotals);

    connect(customerUi->customerTabs, &QTabWidget::currentChanged,
            this, &CustomerPage::refreshDashboard);

    // Initial population
    populateMenu();
    populateCartList();
    updateTotals();
    refreshDashboard();
}

CustomerPage::~CustomerPage()
{
    delete orderControl;
    delete dashboardControl;
    delete menuControl;
    delete customerUi;
}

void CustomerPage::populateMenu()
{
    customerUi->menuCombo->clear();

    // Ask the Control for the menu items
    const QVector<MenuItem*>& items = menuControl->getMenuItems();

    if (items.isEmpty()) {
        customerUi->menuCombo->addItem("(menu is empty — check CafeMenu::buildMenu)");
        customerUi->menuCombo->setEnabled(false);
        customerUi->addButton->setEnabled(false);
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

void CustomerPage::addSelectedItem()
{
    const QVector<MenuItem*>& items = menuControl->getMenuItems();
    if (items.isEmpty()) {
        QMessageBox::warning(this, "Menu Unavailable", "The cafe menu is empty.");
        return;
    }

    const int index = customerUi->menuCombo->currentIndex();
    if (index < 0 || index >= items.size()) {
        QMessageBox::information(this, "No Item Selected", "Please choose a menu item first.");
        return;
    }

    MenuItem* item = items[index];
    const int quantity = customerUi->quantitySpin->value();

    bool found = false;
    for (auto& entry : cart) {
        if (entry.first == item) {
            entry.second += quantity;
            found = true;
            break;
        }
    }
    if (!found) {
        cart.append(qMakePair(item, quantity));
    }

    populateCartList();
    updateTotals();
}

void CustomerPage::removeSelectedItem()
{
    const int row = customerUi->cartList->currentRow();
    if (row < 0 || row >= cart.size()) {
        QMessageBox::information(this, "Nothing Selected", "Click an item in your order to select it, then Remove.");
        return;
    }

    cart.removeAt(row);
    populateCartList();
    updateTotals();
}

void CustomerPage::populateCartList()
{
    customerUi->cartList->clear();
    for (const auto& entry : cart) {
        const QString text = QString("%1 x %2 - $%3")
                                 .arg(entry.second)
                                 .arg(entry.first->getName())
                                 .arg(entry.first->getPrice() * entry.second, 0, 'f', 2);
        customerUi->cartList->addItem(text);
    }
}

void CustomerPage::updateTotals()
{
    // 1. Gather inputs from UI
    double subtotal = 0.0;
    for (const auto& entry : cart) {
        subtotal += entry.first->getPrice() * entry.second;
    }

    CustomerAccount* customer = dashboardControl->getCustomer();
    int requestedPoints = customerUi->pointsSpin->value();
    double requestedCredit = customerUi->creditSpin->value();

    // 2. Ask the Control to do the math and apply business rules
    auto summary = orderControl->calculateSummary(
        subtotal,
        customer->getLoyaltyPointsBalance(),
        customer->getAccountCreditBalance(),
        requestedPoints,
        requestedCredit
    );

    // 3. Update UI based on the Control's response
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
        QString("Account Credit (available: $%1):").arg(customer->getAccountCreditBalance(), 0, 'f', 2));
}

void CustomerPage::placeOrder()
{
    if (cart.isEmpty()) {
        QMessageBox::information(this, "Empty Order", "Add at least one item before placing an order.");
        return;
    }

    // 1. Gather inputs
    CustomerAccount* customer = dashboardControl->getCustomer();
    int pointsUsed = customerUi->pointsSpin->value();
    double creditUsed = customerUi->creditSpin->value();

    // 2. Ask the Control to place the order
    const QString error = orderControl->placeOrder(customer, cart, pointsUsed, creditUsed);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Unable to Place Order", error);
        return;
    }

    // 3. Update UI on success
    Order* order = customer->getCurrentOrder();
    QMessageBox::information(
        this, "Order Placed",
        QString("Order #%1 has been placed.\nAmount charged: $%2")
            .arg(order->getOrderNumber())
            .arg(order->getAmountCharged(), 0, 'f', 2));

    cart.clear();
    populateCartList();
    updateTotals();
    refreshDashboard();
    customerUi->customerTabs->setCurrentWidget(customerUi->dashboardTab);
}

void CustomerPage::refreshDashboard()
{
    CustomerAccount* customer = dashboardControl->getCustomer();

    // Update Account Info
    customerUi->nameValueLabel->setText(customer->getName());
    customerUi->usernameValueLabel->setText(customer->getUsername());
    customerUi->loyaltyNumberValueLabel->setText(QString::number(customer->getLoyaltyPointsNumber()));
    customerUi->pointsBalanceValueLabel->setText(QString("%1 pts").arg(customer->getLoyaltyPointsBalance()));
    customerUi->creditBalanceValueLabel->setText(QString("$%1").arg(customer->getAccountCreditBalance(), 0, 'f', 2));
    customerUi->emailEdit->setText(customer->getEmail());
    customerUi->addressEdit->setText(customer->getHomeAddress());

    // Update Current Order
    Order* current = dashboardControl->getCurrentOrder();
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
        for (const Order::OrderItem& item : current->getItems())
            lines << QString("  %1 x %2").arg(item.quantity).arg(item.menuItem->getName());

        lines << QString("Subtotal: $%1").arg(current->getSubtotal(), 0, 'f', 2);
        lines << QString("Tax (15%): $%1").arg(current->getTax(), 0, 'f', 2);
        lines << QString("Final Price: $%1").arg(current->getFinalPrice(), 0, 'f', 2);
        lines << QString("Loyalty Points Used: %1").arg(current->getLoyaltyPointsUsed());
        lines << QString("Account Credit Used: $%1").arg(current->getAccountCreditUsed(), 0, 'f', 2);
        lines << QString("Amount Charged: $%1").arg(current->getAmountCharged(), 0, 'f', 2);
        lines << QString("Loyalty Points Earned: %1 (credited when order is completed)").arg(current->getLoyaltyPointsEarned());

        customerUi->currentOrderText->setPlainText(lines.join("\n"));
    }

    // Update Order History (last 5)
    QVector<Order*> history = dashboardControl->getOrderHistory();
    const int count = qMin(5, history.size());
    QStringList historyLines;

    if (count == 0) {
        historyLines << "(No completed or cancelled orders yet.)";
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
        historyLines << "";
    }
    customerUi->historyText->setPlainText(historyLines.join("\n"));
}

void CustomerPage::updateContact()
{
    // 1. Gather inputs
    QString email = customerUi->emailEdit->text().trimmed();
    QString address = customerUi->addressEdit->text().trimmed();

    // 2. Ask the Control to validate and update
    const QString error = dashboardControl->updateContactInfo(email, address);
    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Invalid Information", error);
        return;
    }

    // 3. Update UI on success
    QMessageBox::information(this, "Contact Information Updated", "Your email address and home address have been updated.");
    refreshDashboard();
}
