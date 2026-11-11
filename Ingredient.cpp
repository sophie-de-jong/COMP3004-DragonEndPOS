#include "Ingredient.h"

Ingredient::Ingredient(const QString& name, int quantity)
    : name(name), quantity(quantity)
{
}

const QString& Ingredient::getName() const
{
    return name;
}

int Ingredient::getQuantity() const
{
    return quantity;
}
