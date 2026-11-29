#include "ManagerAccount.h"

ManagerAccount::ManagerAccount(const QString &name, const QString &username, int staffId)
    : Account(staffId, name, username)
{
}
