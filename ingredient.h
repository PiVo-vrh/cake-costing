#ifndef INGREDIENT_H
#define INGREDIENT_H

#include <QString>
#include <QJsonObject>

class Ingredient
{
public:
    Ingredient();
    Ingredient(int id, const QString &name, double packagePrice, double packageQuantity, 
               const QString &packageUnit, const QString &category = "");

    int id() const { return m_id; }
    void setId(int id) { m_id = id; }

    QString name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }

    // Цена за пачку
    double packagePrice() const { return m_packagePrice; }
    void setPackagePrice(double price) { m_packagePrice = price; }

    // Количество в пачке
    double packageQuantity() const { return m_packageQuantity; }
    void setPackageQuantity(double quantity) { m_packageQuantity = quantity; }

    // Единица измерения количества в пачке (г, кг, мл, л и т.д.)
    QString packageUnit() const { return m_packageUnit; }
    void setPackageUnit(const QString &unit) { m_packageUnit = unit; }

    QString category() const { return m_category; }
    void setCategory(const QString &category) { m_category = category; }

    // Расчет цены за единицу измерения (для обратной совместимости и расчетов)
    // Возвращает цену за базовую единицу (кг для веса, л для объема)
    double pricePerBaseUnit() const;
    
    // Возвращает базовую единицу измерения (кг, л, шт)
    QString baseUnit() const;

    // Старые методы для обратной совместимости
    double price() const { return pricePerBaseUnit(); }
    QString unit() const { return baseUnit(); }

    // Сериализация
    QJsonObject toJson() const;
    static Ingredient fromJson(const QJsonObject &json);

private:
    int m_id;
    QString m_name;
    double m_packagePrice;      // Цена за пачку
    double m_packageQuantity;   // Количество в пачке
    QString m_packageUnit;      // Единица измерения количества (г, кг, мл, л, шт)
    QString m_category;
    
    // Конвертация единиц измерения в базовые
    double convertToBaseUnit(double value, const QString &unit) const;
};

#endif // INGREDIENT_H

