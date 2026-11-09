#ifndef LOGINCONTROL_H
#define LOGINCONTROL_H

#include <Account.h>
#include <QVector>

class LoginControl
{
public:
    LoginControl();
    ~LoginControl();

    Account* login(const QString &login);

    const QVector<Account*>& getAccounts() const;

private:
    QVector<Account*> accounts;
};

#endif // LOGINCONTROL_H
