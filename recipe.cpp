#include "recipe.h"
#include <QJsonObject>
#include <QJsonArray>

Recipe::Recipe()
    : m_id(0), m_output(1.0), m_overhead(10.0), m_outputUnit("шт")
{
}

Recipe::Recipe(int id, const QString &name, const QString &description)
    : m_id(id), m_name(name), m_description(description), m_output(1.0), m_overhead(10.0), m_outputUnit("шт")
{
}

QJsonObject Recipe::toJson() const
{
    QJsonObject obj;
    obj["id"] = m_id;
    obj["name"] = m_name;
    obj["description"] = m_description;
    obj["output"] = m_output;
    obj["outputUnit"] = m_outputUnit;
    obj["overhead"] = m_overhead;

    QJsonArray itemsArray;
    for (const auto &item : m_items) {
        itemsArray.append(item.toJson());
    }
    obj["items"] = itemsArray;

    return obj;
}

Recipe Recipe::fromJson(const QJsonObject &json)
{
    Recipe recipe;
    recipe.m_id = json["id"].toInt();
    recipe.m_name = json["name"].toString();
    recipe.m_description = json["description"].toString();
    recipe.m_output = json["output"].toDouble(1.0);
    recipe.m_outputUnit = json["outputUnit"].toString("шт");
    recipe.m_overhead = json["overhead"].toDouble(10.0);

    QJsonArray itemsArray = json["items"].toArray();
    for (const auto &value : itemsArray) {
        recipe.m_items.append(RecipeItem::fromJson(value.toObject()));
    }

    return recipe;
}

