#ifndef ACCOUNTREPOSITORY_H
#define ACCOUNTREPOSITORY_H

#include <Account.h>

#include <QString>

class AccountRepository
{
public:
    AccountRepository();

    Account* get(int account_id);
    Account* getByUsername(const QString& username);
    bool save(Account* account);

private:
    Account* buildAccount(const QString& name, const QString& username, int account_id, const QString& role);
};

#endif // ACCOUNTREPOSITORY_H
