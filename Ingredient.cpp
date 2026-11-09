#include "Ingredient.h"

Ingredient::Ingredient(const QString& name, int initialQuantity)
    : name(name), inventoryQuantity(initialQuantity)
{
}

const QString& Ingredient::getName() const
{
    return name;
}

int Ingredient::getInventoryQuantity() const
{
    return inventoryQuantity;
}

void Ingredient::setInventoryQuantity(int quantity)
{
    inventoryQuantity = quantity < 0 ? 0 : quantity;
}

void Ingredient::addInventory(int amount)
{
    if (amount > 0) {
        inventoryQuantity += amount;
    }
}

void Ingredient::deductInventory(int amount)
{
    if (amount > 0) {
        inventoryQuantity -= amount;
        if (inventoryQuantity < 0) {
            inventoryQuantity = 0;
        }
    }
}
