#include "CustomerAccount.h"

CustomerAccount::CustomerAccount(const QString &name, const QString &username, const QString& email, int loyaltyPointsNumber)
    : Account(name, username), loyaltyPointsNumber(loyaltyPointsNumber), email(email)
{
}

const QString& CustomerAccount::getEmail()
{
    return email;
}

int CustomerAccount::getLoyaltyPointsNumber()
{
    return loyaltyPointsNumber;
}
