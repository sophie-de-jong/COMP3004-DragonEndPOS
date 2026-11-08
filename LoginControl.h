#ifndef LOGINCONTROL_H
#define LOGINCONTROL_H

#include <Account.h>
#include <vector>

class LoginControl
{
public:
    LoginControl();
    ~LoginControl();

    Account* login(const QString &username);

private:
    std::vector<Account*> accounts;
};

#endif // LOGINCONTROL_H
