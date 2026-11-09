#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <QString>

class Ingredient
{
public:
    explicit Ingredient(const QString& name);

    const QString& getName() const;

private:
    QString name;
};

#endif // INGREDIENT_H
