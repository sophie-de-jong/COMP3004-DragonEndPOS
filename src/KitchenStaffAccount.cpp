#include "KitchenStaffAccount.h"

KitchenStaffAccount::KitchenStaffAccount(const QString &name, const QString &username, int staffId)
    : Account(name, username), staffId(staffId)
{
}

int KitchenStaffAccount::getStaffId()
{
    return staffId;
}
