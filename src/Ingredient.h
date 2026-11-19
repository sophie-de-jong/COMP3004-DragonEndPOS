#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <QString>

class Ingredient
{
public:
    explicit Ingredient(const QString& name, int quantity);

    const QString& getName() const;
    int getQuantity() const;

private:
    QString name;
    int quantity;
};

#endif // INGREDIENT_H
