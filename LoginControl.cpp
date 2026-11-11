#include "LoginControl.h"

#include <CustomerAccount.h>
#include <KitchenStaffAccount.h>
#include <CashierAccount.h>
#include <ManagerAccount.h>
#include <AdminAccount.h>

LoginControl::LoginControl(StorageManager* storage)
    : storage(storage)
{
}

Account* LoginControl::login(const QString &login)
{
    for (Account* account : storage->getAccounts()) {
        if (account->getUsername() == login || account->getName() == login)
            return account;
    }
    return nullptr;
}
