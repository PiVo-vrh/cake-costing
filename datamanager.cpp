#include "datamanager.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QIODevice>

DataManager::DataManager()
{
    // Путь к файлу данных в директории приложения
    QString appDataPath = QDir::homePath() + "/CakeCostData";
    QDir().mkpath(appDataPath);
    m_dataFile = appDataPath + "/data.json";

    // Попытка загрузить данные при инициализации
    loadFromFile(m_dataFile);
}

DataManager::~DataManager()
{
    // Автосохранение при закрытии
    saveToFile(m_dataFile);
}

void DataManager::addIngredient(const Ingredient &ingredient)
{
    m_ingredients.append(ingredient);
    saveToFile(m_dataFile);
}

void DataManager::updateIngredient(const Ingredient &ingredient)
{
    for (int i = 0; i < m_ingredients.size(); ++i) {
        if (m_ingredients[i].id() == ingredient.id()) {
            m_ingredients[i] = ingredient;
            saveToFile(m_dataFile);
            return;
        }
    }
}

void DataManager::removeIngredient(int id)
{
    for (int i = 0; i < m_ingredients.size(); ++i) {
        if (m_ingredients[i].id() == id) {
            m_ingredients.removeAt(i);
            saveToFile(m_dataFile);
            return;
        }
    }
}

Ingredient DataManager::findIngredient(int id) const
{
    for (const auto &ingredient : m_ingredients) {
        if (ingredient.id() == id) {
            return ingredient;
        }
    }
    return Ingredient();
}

int DataManager::nextIngredientId() const
{
    int maxId = 0;
    for (const auto &ingredient : m_ingredients) {
        if (ingredient.id() > maxId) {
            maxId = ingredient.id();
        }
    }
    return maxId + 1;
}

void DataManager::addRecipe(const Recipe &recipe)
{
    m_recipes.append(recipe);
    saveToFile(m_dataFile);
}

void DataManager::updateRecipe(const Recipe &recipe)
{
    for (int i = 0; i < m_recipes.size(); ++i) {
        if (m_recipes[i].id() == recipe.id()) {
            m_recipes[i] = recipe;
            saveToFile(m_dataFile);
            return;
        }
    }
}

void DataManager::removeRecipe(int id)
{
    for (int i = 0; i < m_recipes.size(); ++i) {
        if (m_recipes[i].id() == id) {
            m_recipes.removeAt(i);
            saveToFile(m_dataFile);
            return;
        }
    }
}

Recipe DataManager::findRecipe(int id) const
{
    for (const auto &recipe : m_recipes) {
        if (recipe.id() == id) {
            return recipe;
        }
    }
    return Recipe();
}

int DataManager::nextRecipeId() const
{
    int maxId = 0;
    for (const auto &recipe : m_recipes) {
        if (recipe.id() > maxId) {
            maxId = recipe.id();
        }
    }
    return maxId + 1;
}

bool DataManager::loadFromFile(const QString &filename)
{
    QFile file(filename);
    if (!file.exists()) {
        return false;
    }

    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        return false;
    }

    QJsonObject root = doc.object();

    // Загрузка ингредиентов
    m_ingredients.clear();
    QJsonArray ingredientsArray = root["ingredients"].toArray();
    for (const auto &value : ingredientsArray) {
        m_ingredients.append(Ingredient::fromJson(value.toObject()));
    }

    // Загрузка рецептов
    m_recipes.clear();
    QJsonArray recipesArray = root["recipes"].toArray();
    for (const auto &value : recipesArray) {
        m_recipes.append(Recipe::fromJson(value.toObject()));
    }

    return true;
}

bool DataManager::saveToFile(const QString &filename)
{
    QJsonObject root;

    // Сохранение ингредиентов
    QJsonArray ingredientsArray;
    for (const auto &ingredient : m_ingredients) {
        ingredientsArray.append(ingredient.toJson());
    }
    root["ingredients"] = ingredientsArray;

    // Сохранение рецептов
    QJsonArray recipesArray;
    for (const auto &recipe : m_recipes) {
        recipesArray.append(recipe.toJson());
    }
    root["recipes"] = recipesArray;

    QJsonDocument doc(root);
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }

    file.write(doc.toJson());
    file.close();
    return true;
}

