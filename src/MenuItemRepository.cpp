
#include "MenuItemRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>
#include <QVariant>
#include <QDebug>

MenuItemRepository::MenuItemRepository()
{
}

const QVector<MenuItem*> MenuItemRepository::getAll()
{
    QVector<MenuItem*> items;

    QSqlQuery query;
    query.prepare("SELECT * FROM menu_items");

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return items;
    }

    while (query.next()) {
        MenuItem* item = buildMenuItem(
            query.value("menu_item_id").toInt(),
            query.value("name").toString(),
            query.value("category").toString(),
            query.value("price").toDouble()
        );

        if (item)
            items.append(item);
    }

    return items;
}

MenuItem* MenuItemRepository::get(int menuItemId)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM menu_items WHERE menu_item_id = :id");
    query.bindValue(":id", menuItemId);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return nullptr;
    }

    if (!query.next())
        return nullptr;

    return buildMenuItem(
        query.value("menu_item_id").toInt(),
        query.value("name").toString(),
        query.value("category").toString(),
        query.value("price").toDouble()
    );
}

MenuItem* MenuItemRepository::getByName(const QString& name)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM menu_items WHERE name = :name");
    query.bindValue(":name", name);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return nullptr;
    }

    if (!query.next())
        return nullptr;

    return buildMenuItem(
        query.value("menu_item_id").toInt(),
        query.value("name").toString(),
        query.value("category").toString(),
        query.value("price").toDouble()
    );
}

MenuItem* MenuItemRepository::buildMenuItem(int id, const QString& name, const QString& categoryString, double price)
{
    MenuItem::Category category;

    if (categoryString == "Sandwich")
        category = MenuItem::Sandwich;
    else if (categoryString == "Hot Beverage")
        category = MenuItem::HotBeverage;
    else if (categoryString == "Cold Beverage")
        category = MenuItem::ColdBeverage;
    else {
        return nullptr;
    }

    QVector<Ingredient> recipe;

    QSqlQuery query;
    query.prepare("SELECT name, quantity FROM ingredients WHERE menu_item_id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return nullptr;
    }

    while (query.next()) {
        recipe.append(Ingredient(query.value("name").toString(), query.value("quantity").toInt()));
    }

    MenuItem* item = new MenuItem(name, category, price, recipe);
    item->setId(id);
    return item;
}

bool MenuItemRepository::save(MenuItem* item)
{
    QSqlQuery query;
    query.prepare("UPDATE menu_items SET name = :name, category = :category, price = :price WHERE menu_item_id = :id");
    query.bindValue(":name", item->getName());
    query.bindValue(":category", item->getCategoryText());
    query.bindValue(":price", item->getPrice());
    query.bindValue(":id", item->getId());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return false;
    }

    return query.numRowsAffected() < 0;
}
