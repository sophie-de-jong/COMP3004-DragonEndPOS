#ifndef MANAGERACCOUNT_H
#define MANAGERACCOUNT_H

#include <Account.h>

class ManagerAccount: public Account
{
public:
    ManagerAccount(const QString &name, const QString &username, int staffId);

    int getStaffId();

private:
    int staffId;
};

#endif // MANAGERACCOUNT_H
