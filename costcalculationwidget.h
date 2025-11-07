#ifndef COSTCALCULATIONWIDGET_H
#define COSTCALCULATIONWIDGET_H

#include "datamanager.h"
#include "recipe.h"
#include "costcalculator.h"
#include <QWidget>
#include <QComboBox>
#include <QTableWidget>
#include <QDoubleSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>

class CostCalculationWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CostCalculationWidget(DataManager *dataManager, QWidget *parent = nullptr);
    void refresh();

public slots:
    void onRecipeSelected(int recipeId);
    void refreshRecipes();

private slots:
    void onRecipeChanged(int index);
    void onOverheadChanged(double value);
    void onCalculateClicked();

private:
    void setupUI();
    void calculate();
    void displayResults(const CostBreakdown &breakdown);

    DataManager *m_dataManager;
    QComboBox *m_recipeComboBox;
    QDoubleSpinBox *m_overheadSpinBox;
    QTableWidget *m_breakdownTable;
    QLabel *m_ingredientsCostLabel;
    QLabel *m_overheadCostLabel;
    QLabel *m_totalCostLabel;
    QLabel *m_costPerUnitLabel;
    QPushButton *m_calculateButton;
    bool m_overheadManuallyChanged; // Флаг, что накладные расходы изменены вручную
};

#endif // COSTCALCULATIONWIDGET_H

