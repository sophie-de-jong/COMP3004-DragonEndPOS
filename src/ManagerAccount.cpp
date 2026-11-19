#include "ManagerAccount.h"

ManagerAccount::ManagerAccount(const QString &name, const QString &username, int staffId)
    : Account(name, username), staffId(staffId)
{
}

int ManagerAccount::getStaffId()
{
    return staffId;
}
