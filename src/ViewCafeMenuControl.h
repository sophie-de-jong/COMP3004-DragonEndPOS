#ifndef VIEWCAFEMENUCONTROL_H
#define VIEWCAFEMENUCONTROL_H

#include <QVector>
#include "MenuItem.h"
#include "StorageManager.h"

class ViewCafeMenuControl
{
public:
    explicit ViewCafeMenuControl(StorageManager* storage);

    const QVector<MenuItem*> getMenuItems() const;
    MenuItem* getMenuItemByName(const QString& name);
    bool saveMenuItem(MenuItem* item);

private:
    StorageManager* storage;
};

#endif // VIEWCAFEMENUCONTROL_H

