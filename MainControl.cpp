#include "MainControl.h"

MainControl::MainControl()
    : storage(new StorageManager())
{
}

StorageManager* MainControl::getStorage()
{
    return storage;
}
