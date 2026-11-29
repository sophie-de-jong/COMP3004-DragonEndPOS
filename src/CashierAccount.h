#ifndef CASHIERACCOUNT_H
#define CASHIERACCOUNT_H

#include <Account.h>

class CashierAccount: public Account
{
public:
    CashierAccount(const QString &name, const QString &username, int staffId);
};

#endif // CASHIERACCOUNT_H
