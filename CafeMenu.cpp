#include "CafeMenu.h"

#include "Ingredient.h"
#include "CustomerAccount.h"

#include <QDate>
#include <QTime>
#include <cmath>

CafeMenu::CafeMenu(const QVector<Account*>& accounts)
    : accounts(accounts),
      orderQueue(new OrderQueue()),
      nextOrderNumber(1001)
{
    buildMenu();
    buildOrderHistories();
    buildOrderCurrent();
}

CafeMenu::~CafeMenu()
{
    for (Order* order : orders)
        delete order;
    orders.clear();

    for (MenuItem* item : menuItems)
        delete item;
    menuItems.clear();

    for (Ingredient* ingredient : ingredients)
        delete ingredient;
    ingredients.clear();

    // Accounts are owned by LoginControl — do not delete here.
}

void CafeMenu::buildMenu()
{
    menuItems.append(new MenuItem(
        "Grilled Wyvern Sandwich", MenuItem::Sandwich, 19.99,
        { { findOrCreateIngredient("Wyvern Tail"),                     1 },
          { findOrCreateIngredient("Hiljiratti Pepper Sauce"),         1 },
          { findOrCreateIngredient("Wild Waybread Slice"),             2 } }));

    menuItems.append(new MenuItem(
        "Mystical Grass Sandwich", MenuItem::Sandwich, 18.99,
        { { findOrCreateIngredient("Black Apple Slices"),              2 },
          { findOrCreateIngredient("Sachamama Grass"),                 3 },
          { findOrCreateIngredient("Pixie Dust"),                      3 },
          { findOrCreateIngredient("Wild Waybread Slice"),             2 } }));

    menuItems.append(new MenuItem(
        "Meatball Sandwich", MenuItem::Sandwich, 15.99,
        { { findOrCreateIngredient("Basilisk Breast"),                 1 },
          { findOrCreateIngredient("Pickled Hoggle Beans"),            3 },
          { findOrCreateIngredient("Butterspice Sauce"),               1 },
          { findOrCreateIngredient("Banana Slug Bun"),                 1 } }));

    menuItems.append(new MenuItem(
        "Warm Giant Newt Milk", MenuItem::HotBeverage, 10.99,
        { { findOrCreateIngredient("Fire Lily Petal"),                 1 },
          { findOrCreateIngredient("Sweet Grass"),                     2 },
          { findOrCreateIngredient("Pixie Dust"),                      2 },
          { findOrCreateIngredient("Olgoi Newt Milk"),                 2 } }));

    menuItems.append(new MenuItem(
        "Haunted Oak Tea", MenuItem::HotBeverage, 8.99,
        { { findOrCreateIngredient("Fire Lily Petal"),                 1 },
          { findOrCreateIngredient("Horned Turban Shell Demon Finger"), 3 },
          { findOrCreateIngredient("Swan Valley Water"),               1 } }));

    menuItems.append(new MenuItem(
        "Fire Spirit Tea", MenuItem::HotBeverage, 7.99,
        { { findOrCreateIngredient("Fire Lily Petal"),                 1 },
          { findOrCreateIngredient("Wyvern Bone Stock"),               1 },
          { findOrCreateIngredient("Swan Valley Water"),               1 } }));

    menuItems.append(new MenuItem(
        "Elvern Espresso", MenuItem::HotBeverage, 6.99,
        { { findOrCreateIngredient("Fire Lily Petal"),                 1 },
          { findOrCreateIngredient("Trollgadda Roe"),                  5 },
          { findOrCreateIngredient("Pixie Dust"),                      1 },
          { findOrCreateIngredient("Sweet Grass"),                     1 },
          { findOrCreateIngredient("Swan Valley Water"),               1 } }));

    menuItems.append(new MenuItem(
        "Frost Newt Milk", MenuItem::ColdBeverage, 11.99,
        { { findOrCreateIngredient("Frostbite Root"),                  1 },
          { findOrCreateIngredient("Sweet Grass"),                     1 },
          { findOrCreateIngredient("Pixie Dust"),                      1 },
          { findOrCreateIngredient("Olgoi Newt Milk"),                 1 } }));

    menuItems.append(new MenuItem(
        "Ice Spirit Tea", MenuItem::ColdBeverage, 7.99,
        { { findOrCreateIngredient("Frostbite Root"),                  1 },
          { findOrCreateIngredient("Snawfus Petals"),                  5 },
          { findOrCreateIngredient("Swan Valley Water"),               1 } }));

    menuItems.append(new MenuItem(
        "Permafrost Water", MenuItem::ColdBeverage, 5.99,
        { { findOrCreateIngredient("Frostbite Root"),                  1 },
          { findOrCreateIngredient("Swan Valley Water"),               1 } }));
}

void CafeMenu::buildOrderHistories()
{
    // ---------------- MUSTIN OPER (moper) — 50 pts, $10.00 credit ----------------
    CustomerAccount* moper = findCustomer("moper");
    if (moper) {
        addHistoryOrder(moper, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 9, 4), QTime(12, 15)),
                        { {"Grilled Wyvern Sandwich", 1}, {"Elvern Espresso", 1} }, 0, 0.00);
        addHistoryOrder(moper, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 9, 18), QTime(9, 40)),
                        { {"Warm Giant Newt Milk", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
        addHistoryOrder(moper, Order::Cancelled, Order::Online,
                        QDateTime(QDate(2026, 10, 2), QTime(15, 5)),
                        { {"Mystical Grass Sandwich", 1}, {"Ice Spirit Tea", 1} }, 5, 4.00);
        addHistoryOrder(moper, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 10, 21), QTime(11, 30)),
                        { {"Meatball Sandwich", 1}, {"Fire Spirit Tea", 1} }, 0, 0.00);
        addHistoryOrder(moper, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 11, 3), QTime(18, 10)),
                        { {"Frost Newt Milk", 1}, {"Permafrost Water", 1} }, 0, 3.00);
    }

    // ---------------- DEJONG BANK (dbank) — 20 pts, $0.00 credit ----------------
    CustomerAccount* dbank = findCustomer("dbank");
    if (dbank) {
        addHistoryOrder(dbank, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 9, 6), QTime(13, 0)),
                        { {"Grilled Wyvern Sandwich", 1}, {"Fire Spirit Tea", 1} }, 0, 0.00);
        addHistoryOrder(dbank, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 9, 20), QTime(10, 20)),
                        { {"Meatball Sandwich", 1}, {"Elvern Espresso", 1} }, 0, 0.00);
        addHistoryOrder(dbank, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 10, 5), QTime(16, 45)),
                        { {"Mystical Grass Sandwich", 1}, {"Warm Giant Newt Milk", 1} }, 0, 0.00);
        addHistoryOrder(dbank, Order::Cancelled, Order::Online,
                        QDateTime(QDate(2026, 10, 19), QTime(14, 10)),
                        { {"Frost Newt Milk", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
        addHistoryOrder(dbank, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 11, 5), QTime(12, 0)),
                        { {"Ice Spirit Tea", 1}, {"Permafrost Water", 2} }, 0, 0.00);
    }

    // ---------------- GOL NORT (gnort) — 100 pts, $20.00 credit ----------------
    CustomerAccount* gnort = findCustomer("gnort");
    if (gnort) {
        addHistoryOrder(gnort, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 9, 8), QTime(11, 5)),
                        { {"Mystical Grass Sandwich", 1}, {"Elvern Espresso", 1} }, 10, 0.00);
        addHistoryOrder(gnort, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 9, 22), QTime(17, 30)),
                        { {"Grilled Wyvern Sandwich", 1}, {"Warm Giant Newt Milk", 1} }, 0, 5.00);
        addHistoryOrder(gnort, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 10, 8), QTime(9, 15)),
                        { {"Frost Newt Milk", 1}, {"Ice Spirit Tea", 1} }, 0, 0.00);
        addHistoryOrder(gnort, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 10, 25), QTime(13, 50)),
                        { {"Meatball Sandwich", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
        addHistoryOrder(gnort, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 11, 7), QTime(15, 25)),
                        { {"Fire Spirit Tea", 1}, {"Permafrost Water", 1} }, 0, 0.00);
    }

    // ---------------- ZANG ZANG (zzang) — 0 pts, $0.00 credit ----------------
    CustomerAccount* zzang = findCustomer("zzang");
    if (zzang) {
        addHistoryOrder(zzang, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 9, 10), QTime(8, 45)),
                        { {"Meatball Sandwich", 1}, {"Frost Newt Milk", 1} }, 0, 0.00);
        addHistoryOrder(zzang, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 9, 24), QTime(10, 10)),
                        { {"Elvern Espresso", 2}, {"Permafrost Water", 1} }, 0, 0.00);
        addHistoryOrder(zzang, Order::Cancelled, Order::Online,
                        QDateTime(QDate(2026, 10, 11), QTime(14, 35)),
                        { {"Grilled Wyvern Sandwich", 1}, {"Ice Spirit Tea", 1} }, 0, 0.00);
        addHistoryOrder(zzang, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 10, 27), QTime(12, 40)),
                        { {"Warm Giant Newt Milk", 1}, {"Fire Spirit Tea", 1} }, 0, 0.00);
        addHistoryOrder(zzang, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 11, 8), QTime(16, 20)),
                        { {"Mystical Grass Sandwich", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
    }

    // ---------------- DLI LAH (dlah) — 30 pts, $5.00 credit ----------------
    CustomerAccount* dlah = findCustomer("dlah");
    if (dlah) {
        addHistoryOrder(dlah, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 9, 12), QTime(12, 50)),
                        { {"Frost Newt Milk", 1}, {"Fire Spirit Tea", 1} }, 0, 5.00);
        addHistoryOrder(dlah, Order::Cancelled, Order::Online,
                        QDateTime(QDate(2026, 9, 26), QTime(9, 30)),
                        { {"Grilled Wyvern Sandwich", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
        addHistoryOrder(dlah, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 10, 14), QTime(11, 15)),
                        { {"Mystical Grass Sandwich", 1}, {"Permafrost Water", 1} }, 0, 0.00);
        addHistoryOrder(dlah, Order::PickedUp, Order::Online,
                        QDateTime(QDate(2026, 10, 29), QTime(15, 0)),
                        { {"Meatball Sandwich", 1}, {"Warm Giant Newt Milk", 1} }, 10, 0.00);
        addHistoryOrder(dlah, Order::PickedUp, Order::InPerson,
                        QDateTime(QDate(2026, 11, 9), QTime(10, 5)),
                        { {"Frost Newt Milk", 1}, {"Elvern Espresso", 1} }, 0, 0.00);
    }
}

void CafeMenu::buildOrderCurrent(){
// ---------------- GOL NORT (gnort) ----------------
//    CustomerAccount* gnort = findCustomer("gnort");
//    if  (gnort) {

//        Order* order = createOrder(gnort, Order::Online, QDateTime::currentDateTime());
//        MenuItem* item = findMenuItem("Mystical Grass Sandwich");
//        if (item)
//            order->addItem(item, 3);
//        gnort->setCurrentOrder(order);
//        orderQueue->enqueue(order);
//    }
// Instead of manually adding info and switching users, we use this function to build current orders to the queue.
    return;
}

Ingredient* CafeMenu::findOrCreateIngredient(const QString& name)
{
    if (Ingredient* existing = findIngredient(name))
        return existing;

    //note: 100 is just a placeholder starting stock for D1
    Ingredient* ingredient = new Ingredient(name, 100);
    ingredients.append(ingredient);
    return ingredient;
}


const QVector<Ingredient*>& CafeMenu::getIngredients() const
{
    return ingredients;
}

Ingredient* CafeMenu::findIngredient(const QString& name) const
{
    for (Ingredient* ingredient : ingredients) {
        if (ingredient->getName() == name)
            return ingredient;
    }
    return nullptr;
}

CustomerAccount* CafeMenu::findCustomer(const QString& username) const
{
    for (Account* account : accounts) {
        if (auto* customer = dynamic_cast<CustomerAccount*>(account)) {
            if (customer->getUsername() == username)
                return customer;
        }
    }
    return nullptr;
}

Order* CafeMenu::addHistoryOrder(CustomerAccount* customer,
                                 Order::Status status,
                                 Order::Type type,
                                 const QDateTime& placedAt,
                                 const QVector<QPair<QString, int>>& itemNames,
                                 int pointsUsed,
                                 double creditUsed)
{
    Order* order = createOrder(customer, type, placedAt);
    for (const auto& entry : itemNames) {
        MenuItem* item = findMenuItem(entry.first);
        if (item)
            order->addItem(item, entry.second);
    }

    order->setStatus(status);

    const int maxPoints = Order::maxRedeemablePoints(order->getSubtotal(),
                                                     customer->getLoyaltyPointsBalance());
    const int usablePoints = qBound(0, pointsUsed, maxPoints);

    double maxCredit = qMin(customer->getAccountCreditBalance(),
                            order->getFinalPrice() - usablePoints);
    if (maxCredit < 0.0)
        maxCredit = 0.0;
    const double usableCredit = qBound(0.0, creditUsed, maxCredit);

    order->applyPayment(usablePoints, usableCredit);

    if (status == Order::Cancelled)
        order->setLoyaltyPointsEarned(0);

    customer->addOrderToHistory(order);

    if (status == Order::PickedUp) {
        customer->addLoyaltyPoints(order->getLoyaltyPointsEarned());
        customer->deductLoyaltyPoints(usablePoints);
        customer->deductAccountCredit(usableCredit);
    } else {
        customer->addAccountCredit(order->getAmountCharged());
    }

    return order;
}

const QVector<MenuItem*>& CafeMenu::getMenuItems() const
{
    return menuItems;
}

MenuItem* CafeMenu::findMenuItem(const QString& name) const
{
    for (MenuItem* item : menuItems) {
        if (item->getName() == name)
            return item;
    }
    return nullptr;
}

OrderQueue* CafeMenu::getOrderQueue() const
{
    return orderQueue;
}


Order* CafeMenu::createOrder(CustomerAccount* customer,
                             Order::Type type,
                             const QDateTime& placedAt)
{
    Order* order = new Order(nextOrderNumber++, customer, type, placedAt);
    orders.append(order);
    return order;
}
