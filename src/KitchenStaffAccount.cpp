#include "KitchenStaffAccount.h"

KitchenStaffAccount::KitchenStaffAccount(const QString &name, const QString &username, int staffId)
    : Account(staffId, name, username)
{
}
