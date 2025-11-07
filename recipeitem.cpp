#include "recipeitem.h"
#include <QJsonObject>

RecipeItem::RecipeItem()
    : m_ingredientId(0), m_quantity(0.0)
{
}

RecipeItem::RecipeItem(int ingredientId, double quantity)
    : m_ingredientId(ingredientId), m_quantity(quantity)
{
}

QJsonObject RecipeItem::toJson() const
{
    QJsonObject obj;
    obj["ingredientId"] = m_ingredientId;
    obj["quantity"] = m_quantity;
    return obj;
}

RecipeItem RecipeItem::fromJson(const QJsonObject &json)
{
    RecipeItem item;
    item.m_ingredientId = json["ingredientId"].toInt();
    item.m_quantity = json["quantity"].toDouble();
    return item;
}

