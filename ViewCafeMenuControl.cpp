#include "ViewCafeMenuControl.h"

ViewCafeMenuControl::ViewCafeMenuControl(StorageManager* storage)
    : storage(storage)
{
}

const QVector<MenuItem*>& ViewCafeMenuControl::getMenuItems() const
{
    return storage->getCafeMenu().getMenuItems();
}
