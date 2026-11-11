#include "MenuItem.h"

MenuItem::MenuItem(const QString& name,
                   Category category,
                   double price,
                   const QVector<Ingredient>& recipe)
    : name(name),
      category(category),
      price(price),
      recipe(recipe)
{
}

const QString& MenuItem::getName() const
{
    return name;
}

MenuItem::Category MenuItem::getCategory() const
{
    return category;
}

double MenuItem::getPrice() const
{
    return price;
}

const QVector<Ingredient>& MenuItem::getRecipe() const
{
    return recipe;
}
