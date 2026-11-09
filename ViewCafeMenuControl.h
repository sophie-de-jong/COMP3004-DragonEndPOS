#ifndef VIEWCAFEMENUCONTROL_H
#define VIEWCAFEMENUCONTROL_H

#include <QVector>
#include "MenuItem.h"
#include "CafeMenu.h"

class ViewCafeMenuControl
{
public:
    explicit ViewCafeMenuControl(CafeMenu* cafe);

    const QVector<MenuItem*>& getMenuItems() const;

private:
    CafeMenu* cafe;
};

#endif // VIEWCAFEMENUCONTROL_H

