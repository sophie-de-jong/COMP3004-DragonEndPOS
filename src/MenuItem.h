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

    int getId() const;
    void setId(int itemId);
    const QString& getName() const;
    Category getCategory() const;
    QString getCategoryText() const;
    double getPrice() const;
    void setPrice(double price);
    const QVector<Ingredient>& getRecipe() const;

private:
    int itemId;
    QString name;
    Category category;
    double price;
    QVector<Ingredient> recipe;
};

#endif // MENUITEM_H
