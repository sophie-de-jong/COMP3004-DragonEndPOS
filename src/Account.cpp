#include "Account.h"

Account::Account(int accountId, const QString& name, const QString& username)
    : accountId(accountId), name(name), username(username)
{
}

int Account::getId()
{
    return accountId;
}

const QString& Account::getUsername()
{
    return username;
}

const QString& Account::getName()
{
    return name;
}
