#ifndef RECIPEITEM_H
#define RECIPEITEM_H

#include "ingredient.h"
#include <QJsonObject>

class RecipeItem
{
public:
    RecipeItem();
    RecipeItem(int ingredientId, double quantity);

    int ingredientId() const { return m_ingredientId; }
    void setIngredientId(int ingredientId) { m_ingredientId = ingredientId; }

    double quantity() const { return m_quantity; }
    void setQuantity(double quantity) { m_quantity = quantity; }

    // Сериализация
    QJsonObject toJson() const;
    static RecipeItem fromJson(const QJsonObject &json);

private:
    int m_ingredientId;
    double m_quantity;
};

#endif // RECIPEITEM_H

