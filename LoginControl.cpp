#include "LoginControl.h"

#include <CustomerAccount.h>
#include <KitchenStaffAccount.h>
#include <CashierAccount.h>
#include <ManagerAccount.h>
#include <AdminAccount.h>
#include <map>
#include <optional>

LoginControl::LoginControl()
{
    accounts = {
        new CustomerAccount("Mustin Oper", "moper", "moper@dwarfoo.com", 1000),
        new CustomerAccount("Dejong Bank", "dbank", "dbank@dwarfoo.com", 1001),
        new CustomerAccount("Gol Nort", "gnort", "gnort@dwarfoo.com", 1002),
        new CustomerAccount("Zang Zang", "zzang", "zzang@dwarfoo.com", 1003),
        new CustomerAccount("Dli Lah", "dlah", "dlah@dwarfoo.com", 1004),
        new KitchenStaffAccount("Ulvopix Zilpa", "uzilpa", 10),
        new KitchenStaffAccount("Mux Stin", "mstin", 20),
        new CashierAccount("John Cash", "jcash", 20),
        new CashierAccount("Gorlin Forbin", "gforbin", 21),
        new ManagerAccount("Archduke Yi Ackermann", "yackermann", 30),
        new AdminAccount("Archmage Erlon Korfle", "aekorfle", 0),
    };
}

LoginControl::~LoginControl()
{
    for (Account* account : accounts) {
        delete account;
    }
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
