#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <QString>

class Account
{
public:
    Account(const QString &name, const QString &username);
    virtual ~Account() = default;

    const QString& getName();
    const QString& getUsername();

private:
    QString name;
    QString username;
};

#endif // ACCOUNT_H
