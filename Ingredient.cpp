#include "Ingredient.h"

Ingredient::Ingredient(const QString& name)
    : name(name)
{
}

const QString& Ingredient::getName() const
{
    return name;
}
