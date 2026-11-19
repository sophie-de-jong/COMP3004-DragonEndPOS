#include "Account.h"

Account::Account(const QString& name, const QString& username)
    : name(name), username(username)
{
}

const QString& Account::getUsername()
{
    return username;
}

const QString& Account::getName()
{
    return name;
}
