#include "ingredient.h"
#include <QJsonObject>
#include <QStringList>

Ingredient::Ingredient()
    : m_id(0), m_packagePrice(0.0), m_packageQuantity(1.0), m_packageUnit("шт")
{
}

Ingredient::Ingredient(int id, const QString &name, double packagePrice, double packageQuantity, 
                       const QString &packageUnit, const QString &category)
    : m_id(id), m_name(name), m_packagePrice(packagePrice), m_packageQuantity(packageQuantity), 
      m_packageUnit(packageUnit), m_category(category)
{
}

double Ingredient::convertToBaseUnit(double value, const QString &unit) const
{
    QString unitLower = unit.toLower();
    
    // Конвертация веса в килограммы
    if (unitLower == "кг" || unitLower == "kg") {
        return value;
    } else if (unitLower == "г" || unitLower == "g") {
        return value / 1000.0;
    } else if (unitLower == "мг" || unitLower == "mg") {
        return value / 1000000.0;
    }
    
    // Конвертация объема в литры
    if (unitLower == "л" || unitLower == "l") {
        return value;
    } else if (unitLower == "мл" || unitLower == "ml") {
        return value / 1000.0;
    }
    
    // Для штук и других единиц возвращаем как есть
    return value;
}

double Ingredient::pricePerBaseUnit() const
{
    if (m_packageQuantity <= 0.0) {
        return 0.0;
    }
    
    double baseQuantity = convertToBaseUnit(m_packageQuantity, m_packageUnit);
    if (baseQuantity <= 0.0) {
        return 0.0;
    }
    
    return m_packagePrice / baseQuantity;
}

QString Ingredient::baseUnit() const
{
    QString unitLower = m_packageUnit.toLower();
    
    // Определяем базовую единицу
    if (unitLower == "г" || unitLower == "кг" || unitLower == "g" || unitLower == "kg" || 
        unitLower == "мг" || unitLower == "mg") {
        return "кг";
    } else if (unitLower == "мл" || unitLower == "л" || unitLower == "ml" || unitLower == "l") {
        return "л";
    } else {
        return "шт";
    }
}

QJsonObject Ingredient::toJson() const
{
    QJsonObject obj;
    obj["id"] = m_id;
    obj["name"] = m_name;
    obj["packagePrice"] = m_packagePrice;
    obj["packageQuantity"] = m_packageQuantity;
    obj["packageUnit"] = m_packageUnit;
    obj["category"] = m_category;
    
    // Для обратной совместимости сохраняем также старые поля
    obj["price"] = pricePerBaseUnit();
    obj["unit"] = baseUnit();
    
    return obj;
}

Ingredient Ingredient::fromJson(const QJsonObject &json)
{
    Ingredient ingredient;
    ingredient.m_id = json["id"].toInt();
    ingredient.m_name = json["name"].toString();
    
    // Пытаемся загрузить новые поля
    if (json.contains("packagePrice") && json.contains("packageQuantity") && json.contains("packageUnit")) {
        ingredient.m_packagePrice = json["packagePrice"].toDouble();
        ingredient.m_packageQuantity = json["packageQuantity"].toDouble();
        ingredient.m_packageUnit = json["packageUnit"].toString();
    } else {
        // Обратная совместимость: загружаем старые поля
        double oldPrice = json["price"].toDouble();
        QString oldUnit = json["unit"].toString();
        ingredient.m_packagePrice = oldPrice;
        ingredient.m_packageQuantity = 1.0;
        ingredient.m_packageUnit = oldUnit;
    }
    
    ingredient.m_category = json["category"].toString();
    return ingredient;
}

