#include "CashierAccount.h"

CashierAccount::CashierAccount(const QString &name, const QString &username, int staffId)
    : Account(name, username), staffId(staffId)
{
}

int CashierAccount::getStaffId()
{
    return staffId;
}
