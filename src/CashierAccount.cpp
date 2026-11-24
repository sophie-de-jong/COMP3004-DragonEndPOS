#include "CashierAccount.h"

CashierAccount::CashierAccount(const QString &name, const QString &username, int staffId)
    : Account(staffId, name, username)
{
}
