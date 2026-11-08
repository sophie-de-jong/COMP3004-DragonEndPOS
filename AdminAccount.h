#ifndef ADMINACCOUNT_H
#define ADMINACCOUNT_H

#include <Account.h>

class AdminAccount: public Account
{
public:
    AdminAccount(const QString &name, const QString &username, int staffId);

    int getStaffId();

private:
    int staffId;
};

#endif // ADMINACCOUNT_H
