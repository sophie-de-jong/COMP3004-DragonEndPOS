#include "AdminAccount.h"

AdminAccount::AdminAccount(const QString &name, const QString &username, int staffId)
    : Account(staffId, name, username)
{
}
