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
    bool ok = false;
    int account_id = login.toInt(&ok);
    
    if (ok) {
        return storage->accounts.get(account_id);
    } else {
        return storage->accounts.getByUsername(login);
    }
    return nullptr;
}
