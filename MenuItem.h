#ifndef MENUITEM_H
#define MENUITEM_H

#include <QString>
#include <QVector>
#include "Ingredient.h"

class MenuItem
{
public:
    enum Category { Sandwich, HotBeverage, ColdBeverage };

    struct RecipeEntry
    {
        Ingredient* ingredient;
        int quantity;
    };

    MenuItem(const QString& name,
             Category category,
             double price,
             const QVector<RecipeEntry>& recipe = QVector<RecipeEntry>());

    const QString& getName() const;
    Category getCategory() const;
    double getPrice() const;
    const QVector<RecipeEntry>& getRecipe() const;

private:
    QString name;
    Category category;
    double price;
    QVector<RecipeEntry> recipe;
};

#endif // MENUITEM_H
