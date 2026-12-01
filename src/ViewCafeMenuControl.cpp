#include "ViewCafeMenuControl.h"

ViewCafeMenuControl::ViewCafeMenuControl(StorageManager* storage)
    : storage(storage)
{
}

const QVector<MenuItem*> ViewCafeMenuControl::getMenuItems() const
{
    return storage->menuItems.getAll();
}

MenuItem* ViewCafeMenuControl::getMenuItemByName(const QString& name)
{
    return storage->menuItems.getByName(name);
}

bool ViewCafeMenuControl::saveMenuItem(MenuItem* item)
{
    return storage->menuItems.save(item);
}
