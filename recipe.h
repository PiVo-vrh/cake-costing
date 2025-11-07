#ifndef RECIPE_H
#define RECIPE_H

#include "recipeitem.h"
#include <QString>
#include <QList>
#include <QJsonObject>
#include <QJsonArray>

class Recipe
{
public:
    Recipe();
    Recipe(int id, const QString &name, const QString &description = "");

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }

    QString description() const { return m_description; }
    void setDescription(const QString &description) { m_description = description; }

    QList<RecipeItem> items() const { return m_items; }
    void setItems(const QList<RecipeItem> &items) { m_items = items; }
    void addItem(const RecipeItem &item) { m_items.append(item); }
    void removeItem(int index) { m_items.removeAt(index); }

    double output() const { return m_output; }
    void setOutput(double output) { m_output = output; }

    QString outputUnit() const { return m_outputUnit; }
    void setOutputUnit(const QString &unit) { m_outputUnit = unit; }

    double overhead() const { return m_overhead; }
    void setOverhead(double overhead) { m_overhead = overhead; }

    // Сериализация
    QJsonObject toJson() const;
    static Recipe fromJson(const QJsonObject &json);

private:
    int m_id;
    QString m_name;
    QString m_description;
    QList<RecipeItem> m_items;
    double m_output;
    QString m_outputUnit;
    double m_overhead; // Процент накладных расходов
};

#endif // RECIPE_H

