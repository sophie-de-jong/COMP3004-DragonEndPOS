#ifndef MAINCONTROL_H
#define MAINCONTROL_H

#include "StorageManager.h"

class MainControl
{
public:
    MainControl();

    StorageManager* getStorage();

private:
    StorageManager* storage;
};

#endif // MAINCONTROL_H
