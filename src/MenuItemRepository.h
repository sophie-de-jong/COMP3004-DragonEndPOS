#ifndef MENUITEMREPOSITORY_H
#define MENUITEMREPOSITORY_H

#include <CafeMenu.h>

class MenuItemRepository
{
public:
    MenuItemRepository();

    const QVector<MenuItem*> getAll();
    MenuItem* get(int menuItemId);
    MenuItem* getByName(const QString& name);
    bool save(MenuItem* item);

private:
    MenuItem* buildMenuItem(int id, const QString& name, const QString& category, double price);
};

#endif // MENUITEMREPOSITORY_H
