#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <QString>

class Account
{
public:
    Account(int accountId, const QString &name, const QString &username);
    virtual ~Account() = default;

    int getId();
    const QString& getName();
    const QString& getUsername();

private:
    int accountId;
    QString name;
    QString username;
};

#endif // ACCOUNT_H
