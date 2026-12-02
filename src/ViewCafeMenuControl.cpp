#include "ViewCafeMenuControl.h"

ViewCafeMenuControl::ViewCafeMenuControl(StorageManager* storage)
    : storage(storage)
{
}

const QVector<MenuItem*> ViewCafeMenuControl::getMenuItems() const
{
    return storage->menuItems.getAll();
}

bool ViewCafeMenuControl::saveMenuItem(MenuItem* item)
{
    return storage->menuItems.save(item);
}
