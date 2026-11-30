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

int MenuItem::getId() const
{
    return itemId;
}

void MenuItem::setId(int itemId)
{
    this->itemId = itemId;
}

const QString& MenuItem::getName() const
{
    return name;
}

MenuItem::Category MenuItem::getCategory() const
{
    return category;
}

QString MenuItem::getCategoryText() const
{
    switch (category) {
    case MenuItem::Sandwich:
        return "Sandwich";
    case MenuItem::HotBeverage:
        return "Hot Beverage";
    case MenuItem::ColdBeverage:
        return "Cold Beverage";
    }
    return "Unknown";
}

double MenuItem::getPrice() const
{
    return price;
}

void MenuItem::setPrice(double price)
{
    this->price = price;
}

const QVector<Ingredient>& MenuItem::getRecipe() const
{
    return recipe;
}
