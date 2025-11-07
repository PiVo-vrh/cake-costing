#include "costcalculator.h"
#include <QHash>

CostBreakdown CostCalculator::calculate(const Recipe &recipe, const QList<Ingredient> &ingredients, double customOverhead)
{
    CostBreakdown breakdown;
    breakdown.items.clear();
    breakdown.ingredientsCost = 0.0;

    // Создаем карту ингредиентов для быстрого поиска
    QHash<int, Ingredient> ingredientMap;
    for (const auto &ingredient : ingredients) {
        ingredientMap[ingredient.id()] = ingredient;
    }

    // Расчет стоимости ингредиентов
    for (const auto &recipeItem : recipe.items()) {
        Ingredient ingredient = ingredientMap.value(recipeItem.ingredientId());
        if (ingredient.id() == 0) {
            continue; // Ингредиент не найден
        }

        CostBreakdown::ItemCost itemCost;
        itemCost.ingredientName = ingredient.name();
        itemCost.unit = ingredient.unit();
        itemCost.quantity = recipeItem.quantity();
        itemCost.pricePerUnit = ingredient.price();
        itemCost.totalCost = ingredient.price() * recipeItem.quantity();

        breakdown.items.append(itemCost);
        breakdown.ingredientsCost += itemCost.totalCost;
    }

    // Накладные расходы
    double overheadPercent = (customOverhead >= 0.0) ? customOverhead : recipe.overhead();
    breakdown.overheadCost = breakdown.ingredientsCost * (overheadPercent / 100.0);
    breakdown.totalCost = breakdown.ingredientsCost + breakdown.overheadCost;

    // Себестоимость на единицу
    if (recipe.output() > 0) {
        breakdown.costPerUnit = breakdown.totalCost / recipe.output();
    } else {
        breakdown.costPerUnit = 0.0;
    }
    breakdown.outputUnit = recipe.outputUnit();

    return breakdown;
}

