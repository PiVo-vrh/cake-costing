#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "ingredient.h"
#include "recipe.h"
#include <QString>
#include <QList>

class DataManager
{
public:
    DataManager();
    ~DataManager();

    // Ингредиенты
    QList<Ingredient> ingredients() const { return m_ingredients; }
    void addIngredient(const Ingredient &ingredient);
    void updateIngredient(const Ingredient &ingredient);
    void removeIngredient(int id);
    Ingredient findIngredient(int id) const;
    int nextIngredientId() const;

    // Рецепты
    QList<Recipe> recipes() const { return m_recipes; }
    void addRecipe(const Recipe &recipe);
    void updateRecipe(const Recipe &recipe);
    void removeRecipe(int id);
    Recipe findRecipe(int id) const;
    int nextRecipeId() const;

    // Сохранение и загрузка
    bool loadFromFile(const QString &filename);
    bool saveToFile(const QString &filename);
    void setDataFile(const QString &filename) { m_dataFile = filename; }
    QString dataFile() const { return m_dataFile; }

private:
    QList<Ingredient> m_ingredients;
    QList<Recipe> m_recipes;
    QString m_dataFile;
};

#endif // DATAMANAGER_H

