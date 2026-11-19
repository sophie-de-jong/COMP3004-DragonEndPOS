#include "StorageManager.h"

#include "Ingredient.h"
#include "CustomerAccount.h"
#include "KitchenStaffAccount.h"
#include "CashierAccount.h"
#include "ManagerAccount.h"
#include "AdminAccount.h"

StorageManager::StorageManager()
    : cafeMenu(), orderQueue(), accounts()
{
    buildCafeMenu();
    buildAccounts();
}

StorageManager::~StorageManager()
{
    for (auto account: accounts)
    {
        delete account;
    }
    accounts.clear();
}

void StorageManager::buildCafeMenu()
{
    cafeMenu.addMenuItem(new MenuItem(
        "Grilled Wyvern Sandwich", MenuItem::Sandwich, 19.99,
        { Ingredient("Wyvern Tail", 1),
          Ingredient("Hiljiratti Pepper Sauce", 1),
          Ingredient("Wild Waybread Slice", 2) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Mystical Grass Sandwich", MenuItem::Sandwich, 18.99,
        { Ingredient("Black Apple Slices", 2),
          Ingredient("Sachamama Grass", 2),
          Ingredient("Pixie Dust", 3),
          Ingredient("Wild Waybread Slice", 2) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Meatball Sandwich", MenuItem::Sandwich, 15.99,
        { Ingredient("Basilisk Breast", 1),
          Ingredient("Pickled Hoggle Beans", 3),
          Ingredient("Butterspice Sauce", 1),
          Ingredient("Banana Slug Bun", 1) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Warm Giant Newt Milk", MenuItem::HotBeverage, 10.99,
        { Ingredient("Fire Lily Petal", 1),
          Ingredient("Sweet Grass", 2),
          Ingredient("Pixie Dust", 2),
          Ingredient("Olgoi Newt Milk", 2) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Haunted Oak Tea", MenuItem::HotBeverage, 8.99,
        { Ingredient("Fire Lily Petal", 1),
          Ingredient("Horned Turban Shell Demon Finger", 3),
          Ingredient("Swan Valley Water", 1) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Fire Spirit Tea", MenuItem::HotBeverage, 7.99,
        { Ingredient("Fire Lily Petal", 1),
          Ingredient("Wyvern Bone Stock", 1),
          Ingredient("Swan Valley Water", 1) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Elvern Espresso", MenuItem::HotBeverage, 6.99,
        { Ingredient("Fire Lily Petal", 1),
          Ingredient("Trollgadda Roe", 5),
          Ingredient("Pixie Dust", 1),
          Ingredient("Sweet Grass", 1),
          Ingredient("Swan Valley Water", 1) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Frost Newt Milk", MenuItem::ColdBeverage, 11.99,
        { Ingredient("Frostbite Root", 1),
          Ingredient("Sweet Grass", 1),
          Ingredient("Pixie Dust", 1),
          Ingredient("Olgoi Newt Milk", 1) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Ice Spirit Tea", MenuItem::ColdBeverage, 7.99,
        { Ingredient("Frostbite Root", 1),
          Ingredient("Snawfus Petals", 5),
          Ingredient("Swan Valley Water", 1) }));

    cafeMenu.addMenuItem(new MenuItem(
        "Permafrost Water", MenuItem::ColdBeverage, 5.99,
        { Ingredient("Frostbite Root", 1),
          Ingredient("Swan Valley Water", 1) }));
}

void StorageManager::buildAccounts()
{
    CustomerAccount* moper = new CustomerAccount("Mustin Oper", "moper", "moper@dwarfoo.com", "12 Ember Lane, Hintonville", 1000, 50, 10.00);
    addHistoryOrder(moper, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 9, 4), QTime(12, 15)),
                                { {"Grilled Wyvern Sandwich", 1}, {"Elvern Espresso", 1} }, 0, 0.00);
    addHistoryOrder(moper, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 9, 18), QTime(9, 40)),
                                { {"Warm Giant Newt Milk", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
    addHistoryOrder(moper, Order::Cancelled, Order::Online, QDateTime(QDate(2026, 10, 2), QTime(15, 5)),
                                { {"Mystical Grass Sandwich", 1}, {"Ice Spirit Tea", 1} }, 5, 4.00);
    addHistoryOrder(moper, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 10, 21), QTime(11, 30)),
                                { {"Meatball Sandwich", 1}, {"Fire Spirit Tea", 1} }, 0, 0.00);
    addHistoryOrder(moper, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 11, 3), QTime(18, 10)),
                                { {"Frost Newt Milk", 1}, {"Permafrost Water", 1} }, 0, 3.00);
    accounts.append(moper);

    CustomerAccount* dbank = new CustomerAccount("Dejong Bank", "dbank", "dbank@dwarfoo.com", "48 Tortoise Way, Hintonville", 1001, 20, 0.00);
    addHistoryOrder(dbank, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 9, 6), QTime(13, 0)),
                                { {"Grilled Wyvern Sandwich", 1}, {"Fire Spirit Tea", 1} }, 0, 0.00);
    addHistoryOrder(dbank, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 9, 20), QTime(10, 20)),
                                { {"Meatball Sandwich", 1}, {"Elvern Espresso", 1} }, 0, 0.00);
    addHistoryOrder(dbank, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 10, 5), QTime(16, 45)),
                                { {"Mystical Grass Sandwich", 1}, {"Warm Giant Newt Milk", 1} }, 0, 0.00);
    addHistoryOrder(dbank, Order::Cancelled, Order::Online, QDateTime(QDate(2026, 10, 19), QTime(14, 10)),
                                { {"Frost Newt Milk", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
    addHistoryOrder(dbank, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 11, 5), QTime(12, 0)),
                                { {"Ice Spirit Tea", 1}, {"Permafrost Water", 2} }, 0, 0.00);
    accounts.append(dbank);

    CustomerAccount* gnort = new CustomerAccount("Gol Nort", "gnort", "gnort@dwarfoo.com", "7 Hare Hollow, Hintonville", 1002, 100, 20.00);
    addHistoryOrder(gnort, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 9, 8), QTime(11, 5)),
                                { {"Mystical Grass Sandwich", 1}, {"Elvern Espresso", 1} }, 10, 0.00);
    addHistoryOrder(gnort, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 9, 22), QTime(17, 30)),
                                { {"Grilled Wyvern Sandwich", 1}, {"Warm Giant Newt Milk", 1} }, 0, 5.00);
    addHistoryOrder(gnort, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 10, 8), QTime(9, 15)),
                                { {"Frost Newt Milk", 1}, {"Ice Spirit Tea", 1} }, 0, 0.00);
    addHistoryOrder(gnort, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 10, 25), QTime(13, 50)),
                                { {"Meatball Sandwich", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
    addHistoryOrder(gnort, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 11, 7), QTime(15, 25)),
                                { {"Fire Spirit Tea", 1}, {"Permafrost Water", 1} }, 0, 0.00);
    accounts.append(gnort);

    CustomerAccount* zzang = new CustomerAccount("Zang Zang", "zzang", "zzang@dwarfoo.com", "101 Mount Doom Road, Hintonville", 1003, 0, 0.00);
    addHistoryOrder(zzang, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 9, 10), QTime(8, 45)),
                                { {"Meatball Sandwich", 1}, {"Frost Newt Milk", 1} }, 0, 0.00);
    addHistoryOrder(zzang, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 9, 24), QTime(10, 10)),
                                { {"Elvern Espresso", 2}, {"Permafrost Water", 1} }, 0, 0.00);
    addHistoryOrder(zzang, Order::Cancelled, Order::Online, QDateTime(QDate(2026, 10, 11), QTime(14, 35)),
                                { {"Grilled Wyvern Sandwich", 1}, {"Ice Spirit Tea", 1} }, 0, 0.00);
    addHistoryOrder(zzang, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 10, 27), QTime(12, 40)),
                                { {"Warm Giant Newt Milk", 1}, {"Fire Spirit Tea", 1} }, 0, 0.00);
    addHistoryOrder(zzang, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 11, 8), QTime(16, 20)),
                                { {"Mystical Grass Sandwich", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
    accounts.append(zzang);

    CustomerAccount* dlah = new CustomerAccount("Dli Lah", "dlah", "dlah@dwarfoo.com", "23 Dragonfly Court, Hintonville", 1004, 30, 5.00);
    addHistoryOrder(dlah, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 9, 12), QTime(12, 50)),
                                { {"Frost Newt Milk", 1}, {"Fire Spirit Tea", 1} }, 0, 5.00);
    addHistoryOrder(dlah, Order::Cancelled, Order::Online, QDateTime(QDate(2026, 9, 26), QTime(9, 30)),
                                { {"Grilled Wyvern Sandwich", 1}, {"Haunted Oak Tea", 1} }, 0, 0.00);
    addHistoryOrder(dlah, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 10, 14), QTime(11, 15)),
                                { {"Mystical Grass Sandwich", 1}, {"Permafrost Water", 1} }, 0, 0.00);
    addHistoryOrder(dlah, Order::PickedUp, Order::Online, QDateTime(QDate(2026, 10, 29), QTime(15, 0)),
                                { {"Meatball Sandwich", 1}, {"Warm Giant Newt Milk", 1} }, 10, 0.00);
    addHistoryOrder(dlah, Order::PickedUp, Order::InPerson, QDateTime(QDate(2026, 11, 9), QTime(10, 5)),
                                { {"Frost Newt Milk", 1}, {"Elvern Espresso", 1} }, 0, 0.00);
    accounts.append(dlah);

    accounts.append(new KitchenStaffAccount("Ulvopix Zilpa", "uzilpa", 10));
    accounts.append(new KitchenStaffAccount("Mux Stin", "mstin", 12));
    accounts.append(new CashierAccount("John Cash", "jcash", 20));
    accounts.append(new CashierAccount("Gorlin Forbin", "gforbin", 21));
    accounts.append(new ManagerAccount("Archduke Yi Ackermann", "yackermann", 30));
    accounts.append(new AdminAccount("Archmage Erlon Korfle", "aekorfle", 40));
}

void StorageManager::addHistoryOrder(CustomerAccount* customer,
                                 Order::Status status,
                                 Order::Type type,
                                 const QDateTime& placedAt,
                                 const QVector<QPair<QString, int>>& itemNames,
                                 int pointsUsed,
                                 double creditUsed)
{
    Order* order = cafeMenu.createOrder(customer, type, placedAt);
    for (const auto& entry : itemNames) {
        MenuItem* item = cafeMenu.getMenuItem(entry.first);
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
}

const QVector<Account*>& StorageManager::getAccounts()
{
    return accounts;
}

CafeMenu& StorageManager::getCafeMenu()
{
    return cafeMenu;
}

OrderQueue& StorageManager::getOrderQueue()
{
    return orderQueue;
}
