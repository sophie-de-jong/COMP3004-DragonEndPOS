#ifndef MENUITEM_H
#define MENUITEM_H

#include <QString>
#include <QVector>
#include "Ingredient.h"

class MenuItem
{
public:
    enum Category { Sandwich, HotBeverage, ColdBeverage };

    MenuItem(const QString& name,
             Category category,
             double price,
             const QVector<Ingredient>& recipe = QVector<Ingredient>());

    const QString& getName() const;
    Category getCategory() const;
    double getPrice() const;
    const QVector<Ingredient>& getRecipe() const;

private:
    QString name;
    Category category;
    double price;
    QVector<Ingredient> recipe;
};

#endif // MENUITEM_H
