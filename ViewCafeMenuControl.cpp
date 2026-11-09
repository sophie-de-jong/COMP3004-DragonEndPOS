#include "ViewCafeMenuControl.h"
#include "CafeMenu.h"

ViewCafeMenuControl::ViewCafeMenuControl(CafeMenu* cafe)
    : cafe(cafe)
{
}

const QVector<MenuItem*>& ViewCafeMenuControl::getMenuItems() const
{
    return cafe->getMenuItems();
}
