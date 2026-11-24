#ifndef KITCHENSTAFFACCOUNT_H
#define KITCHENSTAFFACCOUNT_H

#include <Account.h>

class KitchenStaffAccount: public Account
{
public:
    KitchenStaffAccount(const QString &name, const QString &username, int staffId);
};

#endif // KITCHENSTAFFACCOUNT_H
