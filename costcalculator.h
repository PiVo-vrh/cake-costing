#ifndef COSTCALCULATOR_H
#define COSTCALCULATOR_H

#include "recipe.h"
#include "ingredient.h"
#include <QList>

struct CostBreakdown
{
    struct ItemCost
    {
        QString ingredientName;
        QString unit;
        double quantity;
        double pricePerUnit;
        double totalCost;
    };

    QList<ItemCost> items;
    double ingredientsCost;
    double overheadCost;
    double totalCost;
    double costPerUnit;
    QString outputUnit;
};

class CostCalculator
{
public:
    static CostBreakdown calculate(const Recipe &recipe, const QList<Ingredient> &ingredients, double customOverhead = -1.0);
};

#endif // COSTCALCULATOR_H

