#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <QString>

class Ingredient
{
public:
    //default to 100 units in stock for D1 so nothing accidentally sells out yet.
    explicit Ingredient(const QString& name, int initialQuantity = 100);

    const QString& getName() const;

    //inventory management
    int getInventoryQuantity() const;
    void setInventoryQuantity(int quantity);
    void addInventory(int amount);
    void deductInventory(int amount);

private:
    QString name;
    int inventoryQuantity;
};

#endif // INGREDIENT_H
