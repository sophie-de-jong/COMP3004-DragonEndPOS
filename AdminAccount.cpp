#include "AdminAccount.h"

AdminAccount::AdminAccount(const QString &name, const QString &username, int staffId)
    : Account(name, username), staffId(staffId)
{
}

int AdminAccount::getStaffId()
{
    return staffId;
}
