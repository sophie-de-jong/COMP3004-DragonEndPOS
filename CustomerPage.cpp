#include "CustomerPage.h"
#include "ui_CustomerPage.h"

#include "CafeMenu.h"
#include "OrderControl.h"
#include "Order.h"
#include "MenuItem.h"

#include <QMessageBox>
#include <QSignalBlocker>
#include <QStringList>
#include <algorithm>

CustomerPage::CustomerPage(CustomerAccount* account, CafeMenu* cafe, QWidget *parent)
    : Page(account, parent),
      customerUi(new Ui::CustomerPage),
      customer(account),
      cafe(cafe),
      orderControl(new OrderControl(cafe))
{
    customerUi->setupUi(this);

    customerUi->quantitySpin->setRange(1, 20);
    customerUi->quantitySpin->setValue(1);
    customerUi->pointsSpin->setRange(0, 0);
    customerUi->creditSpin->setDecimals(2);
    customerUi->creditSpin->setRange(0.0, 0.0);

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

    populateMenu();
    populateCartList();
    updateTotals();
    refreshDashboard();
}

CustomerPage::~CustomerPage()
{
    delete orderControl;
    delete customerUi;
}

void CustomerPage::populateMenu()
{
    customerUi->menuCombo->clear();

    const QVector<MenuItem*>& items = cafe->getMenuItems();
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
    const int index = customerUi->menuCombo->currentIndex();
    if (index < 0) {
        QMessageBox::information(this, "No Item Selected",
                                 "Please choose a menu item first.");
        return;
    }

    MenuItem* item = cafe->getMenuItems()[index];
    const int quantity = customerUi->quantitySpin->value();

    bool found = false;
    for (auto& entry : cart) {
        if (entry.first == item) {
            entry.second += quantity;
            found = true;
            break;
        }
    }
    if (!found)
        cart.append(qMakePair(item, quantity));

    populateCartList();
    updateTotals();
}

void CustomerPage::removeSelectedItem()
{
    const int row = customerUi->cartList->currentRow();
    if (row < 0 || row >= cart.size()) {
        QMessageBox::information(this, "Nothing Selected",
                                 "Click an item in your order to select it, then Remove.");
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
    double subtotal = 0.0;
    for (const auto& entry : cart)
        subtotal += entry.first->getPrice() * entry.second;

    const double tax = subtotal * Order::TaxRate;
    const double finalPrice = subtotal + tax;

    const int availablePoints = customer->getLoyaltyPointsBalance();
    const int maxPoints = Order::maxRedeemablePoints(subtotal, availablePoints);
    const double availableCredit = customer->getAccountCreditBalance();

    {
        QSignalBlocker blockPoints(customerUi->pointsSpin);
        QSignalBlocker blockCredit(customerUi->creditSpin);

        customerUi->pointsSpin->setMaximum(qMax(0, maxPoints));
        if (customerUi->pointsSpin->value() > maxPoints)
            customerUi->pointsSpin->setValue(maxPoints);

        double maxCredit = qMin(availableCredit,
                                finalPrice - customerUi->pointsSpin->value());
        if (maxCredit < 0.0)
            maxCredit = 0.0;

        customerUi->creditSpin->setMaximum(maxCredit);
        if (customerUi->creditSpin->value() > maxCredit)
            customerUi->creditSpin->setValue(maxCredit);
    }

    const int pointsUsed = customerUi->pointsSpin->value();
    const double creditUsed = customerUi->creditSpin->value();
    double amountToPay = finalPrice - pointsUsed - creditUsed;
    if (amountToPay < 0.0)
        amountToPay = 0.0;

    customerUi->subtotalValueLabel->setText(QString("$%1").arg(subtotal, 0, 'f', 2));
    customerUi->taxValueLabel->setText(QString("$%1").arg(tax, 0, 'f', 2));
    customerUi->finalValueLabel->setText(QString("$%1").arg(finalPrice, 0, 'f', 2));
    customerUi->amountValueLabel->setText(QString("$%1").arg(amountToPay, 0, 'f', 2));

    customerUi->pointsAvailableLabel->setText(
        QString("Loyalty Points (available: %1):").arg(availablePoints));
    customerUi->creditAvailableLabel->setText(
        QString("Account Credit (available: $%1):").arg(availableCredit, 0, 'f', 2));
}

void CustomerPage::placeOrder()
{
    if (cart.isEmpty()) {
        QMessageBox::information(this, "Empty Order",
                                 "Add at least one item before placing an order.");
        return;
    }

    if (customer->getCurrentOrder()) {
        QMessageBox::information(this, "Order Already In Progress",
                                 "Only one order can be placed at a time");
        return;
    }

    const int pointsUsed = customerUi->pointsSpin->value();
    const double creditUsed = customerUi->creditSpin->value();

    const QString error = orderControl->placeOrder(customer, cart,
                                                   pointsUsed, creditUsed);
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

    cart.clear();
    populateCartList();
    updateTotals();
    refreshDashboard();
    customerUi->customerTabs->setCurrentWidget(customerUi->dashboardTab);
}

void CustomerPage::refreshDashboard()
{
    customerUi->nameValueLabel->setText(customer->getName());
    customerUi->usernameValueLabel->setText(customer->getUsername());
    customerUi->loyaltyNumberValueLabel->setText(
        QString::number(customer->getLoyaltyPointsNumber()));
    customerUi->pointsBalanceValueLabel->setText(
        QString("%1 pts").arg(customer->getLoyaltyPointsBalance()));
    customerUi->creditBalanceValueLabel->setText(
        QString("$%1").arg(customer->getAccountCreditBalance(), 0, 'f', 2));
    customerUi->emailEdit->setText(customer->getEmail());
    customerUi->addressEdit->setText(customer->getHomeAddress());

    Order* current = customer->getCurrentOrder();
    if (!current) {
        customerUi->currentOrderText->setPlainText("You do not have a current order.");
    } else {
        QStringList lines;
        lines << QString("Order #%1 - %2 (%3)")
                     .arg(current->getOrderNumber())
                     .arg(current->getStatusText())
                     .arg(current->getTypeText());
        lines << QString("Placed: %1")
                     .arg(current->getPlacedAt().toString("yyyy-MM-dd:HH:mm"));
        lines << "Items:";
        for (const Order::OrderItem& item : current->getItems())
            lines << QString("  %1 x %2").arg(item.quantity).arg(item.menuItem->getName());

        lines << QString("Subtotal: $%1").arg(current->getSubtotal(), 0, 'f', 2);
        lines << QString("Tax (15%): $%1").arg(current->getTax(), 0, 'f', 2);
        lines << QString("Final Price: $%1").arg(current->getFinalPrice(), 0, 'f', 2);
        lines << QString("Loyalty Points Used: %1").arg(current->getLoyaltyPointsUsed());
        lines << QString("Account Credit Used: $%1")
                     .arg(current->getAccountCreditUsed(), 0, 'f', 2);
        lines << QString("Amount Charged: $%1")
                     .arg(current->getAmountCharged(), 0, 'f', 2);
        lines << QString("Loyalty Points Earned: %1 (credited when order is completed)")
                     .arg(current->getLoyaltyPointsEarned());

        customerUi->currentOrderText->setPlainText(lines.join("\n"));
    }

    QVector<Order*> history = customer->getOrderHistory();
    std::sort(history.begin(), history.end(),
              [](Order* a, Order* b) { return a->getPlacedAt() > b->getPlacedAt(); });

    const int count = qMin(5, history.size());
    QStringList historyLines;
    if (count == 0)
        historyLines << "(No completed or cancelled orders yet.)";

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
    const QString email = customerUi->emailEdit->text().trimmed();
    const QString address = customerUi->addressEdit->text().trimmed();

    if (email.isEmpty() || !email.contains('@')) {
        QMessageBox::warning(this, "Invalid Email",
                             "Please enter a valid email address.");
        return;
    }

    if (address.isEmpty()) {
        QMessageBox::warning(this, "Invalid Address",
                             "Please enter your home address.");
        return;
    }

    customer->setEmail(email);
    customer->setHomeAddress(address);

    QMessageBox::information(this, "Contact Information Updated",
                             "Your email address and home address have been updated.");
    refreshDashboard();
}

