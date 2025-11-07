#include "costcalculationwidget.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QGroupBox>

CostCalculationWidget::CostCalculationWidget(DataManager *dataManager, QWidget *parent)
    : QWidget(parent), m_dataManager(dataManager), m_overheadManuallyChanged(false)
{
    setupUI();
    refresh();
}

void CostCalculationWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    // Выбор рецепта
    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(10);
    formLayout->setLabelAlignment(Qt::AlignRight);
    
    QLabel *recipeLabel = new QLabel("Рецепт:", this);
    recipeLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_recipeComboBox = new QComboBox(this);
    m_recipeComboBox->setMinimumHeight(30);
    connect(m_recipeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &CostCalculationWidget::onRecipeChanged);
    formLayout->addRow(recipeLabel, m_recipeComboBox);

    QLabel *overheadLabel = new QLabel("Накладные расходы:", this);
    overheadLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_overheadSpinBox = new QDoubleSpinBox(this);
    m_overheadSpinBox->setMinimum(0.0);
    m_overheadSpinBox->setMaximum(100.0);
    m_overheadSpinBox->setDecimals(1);
    m_overheadSpinBox->setSuffix(" %");
    m_overheadSpinBox->setValue(10.0);
    m_overheadSpinBox->setMinimumHeight(30);
    // Подключаем сигнал изменения значения (не от программного изменения)
    connect(m_overheadSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double value) {
                // Игнорируем программные изменения (когда value == 0 и мы загружаем из рецепта)
                if (value > 0.0) {
                    m_overheadManuallyChanged = true;
                    onOverheadChanged(value);
                }
            });
    formLayout->addRow(overheadLabel, m_overheadSpinBox);

    m_calculateButton = new QPushButton("🔄 Пересчитать", this);
    m_calculateButton->setMinimumHeight(35);
    m_calculateButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; }"
        "QPushButton:hover { background-color: #45a049; }"
        "QPushButton:pressed { background-color: #388e3c; }"
    );
    connect(m_calculateButton, &QPushButton::clicked, this, &CostCalculationWidget::onCalculateClicked);
    formLayout->addRow("", m_calculateButton);

    mainLayout->addLayout(formLayout);

    // Детализация по ингредиентам
    QLabel *breakdownLabel = new QLabel("Детализация по ингредиентам:", this);
    breakdownLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #333; margin-top: 5px;");
    mainLayout->addWidget(breakdownLabel);
    m_breakdownTable = new QTableWidget(this);
    m_breakdownTable->setColumnCount(5);
    m_breakdownTable->setHorizontalHeaderLabels({"Ингредиент", "Количество", "Единица", "Цена за ед.", "Стоимость"});
    m_breakdownTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_breakdownTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_breakdownTable->horizontalHeader()->setStretchLastSection(true);
    mainLayout->addWidget(m_breakdownTable);

    // Итоговые результаты
    QGroupBox *resultsGroup = new QGroupBox("💰 Итоговые результаты", this);
    resultsGroup->setStyleSheet(
        "QGroupBox { font-weight: bold; font-size: 14px; color: #2196F3; }"
        "QGroupBox::title { padding: 0 10px; }"
    );
    QFormLayout *resultsLayout = new QFormLayout(resultsGroup);
    resultsLayout->setSpacing(10);
    resultsLayout->setLabelAlignment(Qt::AlignRight);
    
    QLabel *ingredientsCostLabel = new QLabel("Стоимость ингредиентов:", this);
    ingredientsCostLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_ingredientsCostLabel = new QLabel("0.00 руб.", this);
    m_ingredientsCostLabel->setStyleSheet("font-size: 13px; color: #333;");
    
    QLabel *overheadCostLabel = new QLabel("Накладные расходы:", this);
    overheadCostLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_overheadCostLabel = new QLabel("0.00 руб.", this);
    m_overheadCostLabel->setStyleSheet("font-size: 13px; color: #333;");
    
    QLabel *totalCostLabel = new QLabel("Итоговая себестоимость:", this);
    totalCostLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #2196F3;");
    m_totalCostLabel = new QLabel("0.00 руб.", this);
    m_totalCostLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #1976D2;");
    
    QLabel *costPerUnitLabel = new QLabel("Себестоимость на единицу:", this);
    costPerUnitLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #4CAF50;");
    m_costPerUnitLabel = new QLabel("0.00 руб.", this);
    m_costPerUnitLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #388e3c;");

    resultsLayout->addRow(ingredientsCostLabel, m_ingredientsCostLabel);
    resultsLayout->addRow(overheadCostLabel, m_overheadCostLabel);
    resultsLayout->addRow(totalCostLabel, m_totalCostLabel);
    resultsLayout->addRow(costPerUnitLabel, m_costPerUnitLabel);

    mainLayout->addWidget(resultsGroup);
    mainLayout->addStretch();
}

void CostCalculationWidget::refresh()
{
    refreshRecipes();
}

void CostCalculationWidget::refreshRecipes()
{
    m_recipeComboBox->clear();
    QList<Recipe> recipes = m_dataManager->recipes();
    for (const auto &recipe : recipes) {
        m_recipeComboBox->addItem(recipe.name(), recipe.id());
    }

    // Сбрасываем флаг ручного изменения при обновлении списка
    m_overheadManuallyChanged = false;

    if (m_recipeComboBox->count() > 0) {
        // Загружаем накладные расходы из первого рецепта
        int recipeId = m_recipeComboBox->currentData().toInt();
        Recipe recipe = m_dataManager->findRecipe(recipeId);
        if (recipe.id() != 0) {
            m_overheadSpinBox->blockSignals(true);
            m_overheadSpinBox->setValue(recipe.overhead());
            m_overheadSpinBox->blockSignals(false);
        }
        calculate();
    }
}

void CostCalculationWidget::onRecipeSelected(int recipeId)
{
    int index = m_recipeComboBox->findData(recipeId);
    if (index >= 0) {
        // При программном выборе рецепта загружаем накладные расходы только если не изменены вручную
        if (!m_overheadManuallyChanged) {
            Recipe recipe = m_dataManager->findRecipe(recipeId);
            if (recipe.id() != 0) {
                m_overheadSpinBox->blockSignals(true);
                m_overheadSpinBox->setValue(recipe.overhead());
                m_overheadSpinBox->blockSignals(false);
            }
        }
        m_recipeComboBox->setCurrentIndex(index);
    }
}

void CostCalculationWidget::onRecipeChanged(int index)
{
    Q_UNUSED(index);
    if (m_recipeComboBox->count() > 0) {
        // При смене рецепта загружаем накладные расходы из рецепта только если они не были изменены вручную
        if (!m_overheadManuallyChanged) {
            int recipeId = m_recipeComboBox->currentData().toInt();
            Recipe recipe = m_dataManager->findRecipe(recipeId);
            if (recipe.id() != 0) {
                // Временно отключаем сигнал, чтобы не установить флаг manual change
                m_overheadSpinBox->blockSignals(true);
                m_overheadSpinBox->setValue(recipe.overhead());
                m_overheadSpinBox->blockSignals(false);
            }
        }
        calculate();
    }
}

void CostCalculationWidget::onOverheadChanged(double value)
{
    Q_UNUSED(value);
    if (m_recipeComboBox->count() > 0) {
        calculate();
    }
}

void CostCalculationWidget::onCalculateClicked()
{
    calculate();
}

void CostCalculationWidget::calculate()
{
    if (m_recipeComboBox->count() == 0) {
        return;
    }

    int recipeId = m_recipeComboBox->currentData().toInt();
    Recipe recipe = m_dataManager->findRecipe(recipeId);
    if (recipe.id() == 0) {
        return;
    }

    // Используем текущее значение накладных расходов (либо из рецепта, либо измененное пользователем)
    double overhead = m_overheadSpinBox->value();
    CostBreakdown breakdown = CostCalculator::calculate(recipe, m_dataManager->ingredients(), overhead);

    displayResults(breakdown);
}

void CostCalculationWidget::displayResults(const CostBreakdown &breakdown)
{
    // Детализация
    m_breakdownTable->setRowCount(0);
    for (const auto &item : breakdown.items) {
        int row = m_breakdownTable->rowCount();
        m_breakdownTable->insertRow(row);

        m_breakdownTable->setItem(row, 0, new QTableWidgetItem(item.ingredientName));
        m_breakdownTable->setItem(row, 1, new QTableWidgetItem(QString::number(item.quantity, 'f', 3)));
        m_breakdownTable->setItem(row, 2, new QTableWidgetItem(item.unit));
        m_breakdownTable->setItem(row, 3, new QTableWidgetItem(QString::number(item.pricePerUnit, 'f', 2) + " руб."));
        m_breakdownTable->setItem(row, 4, new QTableWidgetItem(QString::number(item.totalCost, 'f', 2) + " руб."));
    }

    // Итоги
    m_ingredientsCostLabel->setText(QString::number(breakdown.ingredientsCost, 'f', 2) + " руб.");
    m_overheadCostLabel->setText(QString::number(breakdown.overheadCost, 'f', 2) + " руб.");
    m_totalCostLabel->setText(QString::number(breakdown.totalCost, 'f', 2) + " руб.");
    m_costPerUnitLabel->setText(QString::number(breakdown.costPerUnit, 'f', 2) + " руб. / " + breakdown.outputUnit);
}

