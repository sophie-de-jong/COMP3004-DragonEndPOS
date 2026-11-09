#include "LoginControl.h"

#include <CustomerAccount.h>
#include <KitchenStaffAccount.h>
#include <CashierAccount.h>
#include <ManagerAccount.h>
#include <AdminAccount.h>

LoginControl::LoginControl()
{
    // Customers: name, username, email, home address, loyalty number,
    //            opening points balance, opening account credit balance
    accounts = {
        new CustomerAccount("Mustin Oper", "moper", "moper@dwarfoo.com", "12 Ember Lane, Hintonville", 1000, 50, 10.00),
        new CustomerAccount("Dejong Bank", "dbank", "dbank@dwarfoo.com", "48 Tortoise Way, Hintonville", 1001, 20, 0.00),
        new CustomerAccount("Gol Nort", "gnort", "gnort@dwarfoo.com", "7 Hare Hollow, Hintonville", 1002, 100, 20.00),
        new CustomerAccount("Zang Zang", "zzang", "zzang@dwarfoo.com", "101 Mount Doom Road, Hintonville", 1003, 0, 0.00),
        new CustomerAccount("Dli Lah", "dlah", "dlah@dwarfoo.com", "23 Dragonfly Court, Hintonville", 1004, 30, 5.00),
        new KitchenStaffAccount("Ulvopix Zilpa", "uzilpa", 10),
        new KitchenStaffAccount("Mux Stin", "mstin", 12),
        new CashierAccount("John Cash", "jcash", 20),
        new CashierAccount("Gorlin Forbin", "gforbin", 21),
        new ManagerAccount("Archduke Yi Ackermann", "yackermann", 30),
        new AdminAccount("Archmage Erlon Korfle", "aekorfle", 40),
    };
}

LoginControl::~LoginControl()
{
    for (Account* account : accounts)
        delete account;
    accounts.clear();
}

Account* LoginControl::login(const QString &login)
{
    for (Account* account : accounts) {
        if (account->getUsername() == login || account->getName() == login)
            return account;
    }
    return nullptr;
}

const QVector<Account*>& LoginControl::getAccounts() const
{
    return accounts;
}
