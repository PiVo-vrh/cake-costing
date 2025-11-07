#ifndef INGREDIENTDIALOG_H
#define INGREDIENTDIALOG_H

#include "ingredient.h"
#include <QDialog>
#include <QLineEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>

class IngredientDialog : public QDialog
{
    Q_OBJECT

public:
    explicit IngredientDialog(QWidget *parent = nullptr);
    void setIngredient(const Ingredient &ingredient);
    Ingredient getIngredient() const;

private slots:
    void onAccepted();
    void updatePricePerUnit();

private:
    void setupUI();

    QLineEdit *m_nameEdit;
    QDoubleSpinBox *m_packageQuantitySpinBox;
    QComboBox *m_packageUnitComboBox;
    QDoubleSpinBox *m_packagePriceSpinBox;
    QLineEdit *m_categoryEdit;
    QLabel *m_pricePerUnitLabel; // Показывает рассчитанную цену за единицу
    int m_id;
};

#endif // INGREDIENTDIALOG_H

