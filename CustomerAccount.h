#ifndef CUSTOMERACCOUNT_H
#define CUSTOMERACCOUNT_H

#include <Account.h>

class CustomerAccount: public Account
{
public:
    CustomerAccount(const QString &name, const QString &username, const QString &email, int loyaltyPointsNumber);

    const QString& getEmail();
    int getLoyaltyPointsNumber();

private:
    int loyaltyPointsNumber;
    const QString &email;
};

#endif // CUSTOMERACCOUNT_H
