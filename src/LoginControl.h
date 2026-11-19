#ifndef LOGINCONTROL_H
#define LOGINCONTROL_H

#include <QVector>
#include "StorageManager.h"
#include "Account.h"

class LoginControl
{
public:
    LoginControl(StorageManager* storage);

    Account* login(const QString &login);

private:
    StorageManager* storage;
};

#endif // LOGINCONTROL_H
