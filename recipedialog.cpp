#include "recipedialog.h"
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QStringList>

RecipeDialog::RecipeDialog(DataManager *dataManager, QWidget *parent)
    : QDialog(parent), m_dataManager(dataManager), m_id(0)
{
    setupUI();
    setWindowTitle("Добавить рецепт");
    resize(700, 600);
}

void RecipeDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(12);
    formLayout->setLabelAlignment(Qt::AlignRight);

    QLabel *nameLabel = new QLabel("Название торта:", this);
    nameLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setMinimumHeight(30);
    formLayout->addRow(nameLabel, m_nameEdit);

    QLabel *descLabel = new QLabel("Описание:", this);
    descLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_descriptionEdit = new QTextEdit(this);
    m_descriptionEdit->setMaximumHeight(80);
    m_descriptionEdit->setMinimumHeight(60);
    formLayout->addRow(descLabel, m_descriptionEdit);

    QLabel *outputLabel = new QLabel("Выход продукции:", this);
    outputLabel->setStyleSheet("font-weight: bold; color: #555;");
    QHBoxLayout *outputLayout = new QHBoxLayout();
    outputLayout->setSpacing(5);
    m_outputSpinBox = new QDoubleSpinBox(this);
    m_outputSpinBox->setMinimum(0.01);
    m_outputSpinBox->setMaximum(10000.0);
    m_outputSpinBox->setDecimals(2);
    m_outputSpinBox->setMinimumHeight(30);
    m_outputUnitComboBox = new QComboBox(this);
    m_outputUnitComboBox->setEditable(true);
    m_outputUnitComboBox->setMinimumHeight(30);
    m_outputUnitComboBox->addItems({"шт", "кг", "г"});
    outputLayout->addWidget(m_outputSpinBox);
    outputLayout->addWidget(m_outputUnitComboBox);
    formLayout->addRow(outputLabel, outputLayout);

    QLabel *overheadLabel = new QLabel("Накладные расходы:", this);
    overheadLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_overheadSpinBox = new QDoubleSpinBox(this);
    m_overheadSpinBox->setMinimum(0.0);
    m_overheadSpinBox->setMaximum(100.0);
    m_overheadSpinBox->setDecimals(1);
    m_overheadSpinBox->setSuffix(" %");
    m_overheadSpinBox->setValue(10.0);
    m_overheadSpinBox->setMinimumHeight(30);
    formLayout->addRow(overheadLabel, m_overheadSpinBox);

    mainLayout->addLayout(formLayout);

    // Ингредиенты
    QLabel *ingredientsLabel = new QLabel("📋 Ингредиенты:", this);
    ingredientsLabel->setStyleSheet("font-weight: bold; font-size: 14px; color: #333; margin-top: 10px;");
    mainLayout->addWidget(ingredientsLabel);

    m_ingredientsTable = new QTableWidget(this);
    m_ingredientsTable->setColumnCount(4);
    m_ingredientsTable->setHorizontalHeaderLabels({"ID", "Ингредиент", "Количество", "Цена за ед."});
    m_ingredientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_ingredientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_ingredientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_ingredientsTable->horizontalHeader()->setStretchLastSection(true);
    m_ingredientsTable->setColumnHidden(0, true); // Скрываем столбец ID
    mainLayout->addWidget(m_ingredientsTable);

    // Добавление ингредиентов
    QHBoxLayout *ingredientLayout = new QHBoxLayout();
    ingredientLayout->setSpacing(10);
    m_ingredientComboBox = new QComboBox(this);
    m_ingredientComboBox->setMinimumHeight(30);
    
    // Обновление списка ингредиентов после создания комбобокса
    populateIngredientsTable();
    
    // Подключаем сигнал изменения выбранного ингредиента для обновления единиц измерения
    connect(m_ingredientComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &RecipeDialog::onIngredientSelectionChanged);
    
    m_quantitySpinBox = new QDoubleSpinBox(this);
    m_quantitySpinBox->setMinimum(0.001);
    m_quantitySpinBox->setMaximum(10000.0);
    m_quantitySpinBox->setDecimals(3);
    m_quantitySpinBox->setMinimumHeight(30);
    m_quantitySpinBox->setMinimumWidth(100);
    
    // Комбобокс для выбора единицы измерения количества
    m_quantityUnitComboBox = new QComboBox(this);
    m_quantityUnitComboBox->setEditable(false);
    m_quantityUnitComboBox->setMinimumHeight(30);
    m_quantityUnitComboBox->setMinimumWidth(70);
    // Единицы будут установлены в onIngredientSelectionChanged
    m_quantityUnitComboBox->addItems({"г", "кг", "мл", "л", "шт"});
    
    QPushButton *addIngredientButton = new QPushButton("➕ Добавить", this);
    addIngredientButton->setMinimumHeight(35);
    addIngredientButton->setStyleSheet(
        "QPushButton { background-color: #4CAF50; }"
        "QPushButton:hover { background-color: #45a049; }"
    );
    connect(addIngredientButton, &QPushButton::clicked, this, &RecipeDialog::onAddIngredientClicked);
    QPushButton *removeIngredientButton = new QPushButton("🗑️ Удалить", this);
    removeIngredientButton->setMinimumHeight(35);
    removeIngredientButton->setStyleSheet(
        "QPushButton { background-color: #f44336; }"
        "QPushButton:hover { background-color: #da190b; }"
    );
    connect(removeIngredientButton, &QPushButton::clicked, this, &RecipeDialog::onRemoveIngredientClicked);

    QLabel *ingLabel = new QLabel("Ингредиент:", this);
    ingLabel->setStyleSheet("font-weight: bold; color: #555;");
    ingredientLayout->addWidget(ingLabel);
    ingredientLayout->addWidget(m_ingredientComboBox);
    QLabel *qtyLabel = new QLabel("Количество:", this);
    qtyLabel->setStyleSheet("font-weight: bold; color: #555;");
    ingredientLayout->addWidget(qtyLabel);
    
    // Группируем количество и единицу измерения в одном layout
    QHBoxLayout *quantityLayout = new QHBoxLayout();
    quantityLayout->setSpacing(5);
    quantityLayout->addWidget(m_quantitySpinBox);
    quantityLayout->addWidget(m_quantityUnitComboBox);
    ingredientLayout->addLayout(quantityLayout);
    
    ingredientLayout->addWidget(addIngredientButton);
    ingredientLayout->addWidget(removeIngredientButton);
    ingredientLayout->addStretch();

    mainLayout->addLayout(ingredientLayout);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &RecipeDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);
    
    // Инициализируем единицы измерения на основе первого ингредиента (если есть)
    if (m_ingredientComboBox->count() > 0) {
        onIngredientSelectionChanged();
    }
}

void RecipeDialog::populateIngredientsTable()
{
    if (!m_ingredientComboBox || !m_dataManager) {
        return;
    }
    
    m_ingredientComboBox->clear();
    QList<Ingredient> ingredients = m_dataManager->ingredients();
    for (const auto &ingredient : ingredients) {
        m_ingredientComboBox->addItem(
            QString("%1 (%2)").arg(ingredient.name()).arg(ingredient.unit()),
            ingredient.id());
    }
}

void RecipeDialog::setRecipe(const Recipe &recipe)
{
    m_id = recipe.id();
    m_nameEdit->setText(recipe.name());
    m_descriptionEdit->setPlainText(recipe.description());
    m_outputSpinBox->setValue(recipe.output());
    m_outputUnitComboBox->setCurrentText(recipe.outputUnit());
    m_overheadSpinBox->setValue(recipe.overhead());

    // Обновляем список ингредиентов в комбобоксе
    populateIngredientsTable();

    m_ingredientsTable->setRowCount(0);
    for (const auto &item : recipe.items()) {
        Ingredient ingredient = m_dataManager->findIngredient(item.ingredientId());
        if (ingredient.id() == 0) continue;

        int row = m_ingredientsTable->rowCount();
        m_ingredientsTable->insertRow(row);
        // Столбец 0 - ID (скрытый для данных)
        m_ingredientsTable->setItem(row, 0, new QTableWidgetItem(QString::number(item.ingredientId())));
        // Столбец 1 - Название
        m_ingredientsTable->setItem(row, 1, new QTableWidgetItem(ingredient.name()));
        // Столбец 2 - Количество (показываем в базовых единицах, но можно было бы показать в удобных)
        QString quantityText = QString("%1 %2")
            .arg(item.quantity(), 0, 'f', 3)
            .arg(ingredient.baseUnit());
        m_ingredientsTable->setItem(row, 2, new QTableWidgetItem(quantityText));
        // Столбец 3 - Цена за единицу
        QString priceInfo = QString("%1 руб. / %2")
            .arg(ingredient.pricePerBaseUnit(), 0, 'f', 2)
            .arg(ingredient.baseUnit());
        m_ingredientsTable->setItem(row, 3, new QTableWidgetItem(priceInfo));
    }
    setWindowTitle("Редактировать рецепт");
}

Recipe RecipeDialog::getRecipe() const
{
    Recipe recipe(m_id, m_nameEdit->text(), m_descriptionEdit->toPlainText());
    recipe.setOutput(m_outputSpinBox->value());
    recipe.setOutputUnit(m_outputUnitComboBox->currentText());
    recipe.setOverhead(m_overheadSpinBox->value());

    QList<RecipeItem> items;
    for (int i = 0; i < m_ingredientsTable->rowCount(); ++i) {
        QTableWidgetItem *idItem = m_ingredientsTable->item(i, 0);
        QTableWidgetItem *quantityItem = m_ingredientsTable->item(i, 2);
        
        if (!idItem || !quantityItem) {
            continue; // Пропускаем строки с отсутствующими элементами
        }
        
        bool ok;
        int ingredientId = idItem->text().toInt(&ok);
        if (!ok) continue;
        
        // Извлекаем числовое значение из строки "количество единица"
        QString quantityText = quantityItem->text();
        // Убираем единицу измерения и оставляем только число
        QStringList parts = quantityText.split(' ', Qt::SkipEmptyParts);
        double quantity = 0.0;
        if (!parts.isEmpty()) {
            quantity = parts[0].toDouble(&ok);
            if (!ok) continue;
        }
        
        items.append(RecipeItem(ingredientId, quantity));
    }
    recipe.setItems(items);

    return recipe;
}

void RecipeDialog::onIngredientSelectionChanged()
{
    if (m_ingredientComboBox->currentIndex() < 0) {
        return;
    }
    
    int ingredientId = m_ingredientComboBox->currentData().toInt();
    Ingredient ingredient = m_dataManager->findIngredient(ingredientId);
    
    if (ingredient.id() == 0) {
        return;
    }
    
    // Определяем доступные единицы измерения на основе типа ингредиента
    QString baseUnit = ingredient.baseUnit();
    m_quantityUnitComboBox->clear();
    
    if (baseUnit == "кг") {
        // Для весовых ингредиентов предлагаем г и кг
        m_quantityUnitComboBox->addItems({"г", "кг"});
        m_quantityUnitComboBox->setCurrentText("г"); // По умолчанию граммы
    } else if (baseUnit == "л") {
        // Для объемных ингредиентов предлагаем мл и л
        m_quantityUnitComboBox->addItems({"мл", "л"});
        m_quantityUnitComboBox->setCurrentText("мл"); // По умолчанию миллилитры
    } else {
        // Для штучных ингредиентов только шт
        m_quantityUnitComboBox->addItems({"шт"});
        m_quantityUnitComboBox->setCurrentText("шт");
    }
}

void RecipeDialog::onAddIngredientClicked()
{
    if (m_ingredientComboBox->currentIndex() < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите ингредиент.");
        return;
    }

    int ingredientId = m_ingredientComboBox->currentData().toInt();
    Ingredient ingredient = m_dataManager->findIngredient(ingredientId);
    
    if (ingredient.id() == 0) {
        QMessageBox::warning(this, "Ошибка", "Ингредиент не найден.");
        return;
    }

    // Проверка на дубликаты
    for (int i = 0; i < m_ingredientsTable->rowCount(); ++i) {
        QTableWidgetItem *idItem = m_ingredientsTable->item(i, 0);
        if (idItem && idItem->text().toInt() == ingredientId) {
            QMessageBox::warning(this, "Предупреждение", "Этот ингредиент уже добавлен в рецепт.");
            return;
        }
    }

    // Конвертируем введенное количество в базовую единицу
    double inputQuantity = m_quantitySpinBox->value();
    QString inputUnit = m_quantityUnitComboBox->currentText();
    double baseQuantity = convertToBaseUnit(inputQuantity, inputUnit, ingredient.baseUnit());

    int row = m_ingredientsTable->rowCount();
    m_ingredientsTable->insertRow(row);
    // Столбец 0 - ID (скрытый для данных)
    m_ingredientsTable->setItem(row, 0, new QTableWidgetItem(QString::number(ingredientId)));
    // Столбец 1 - Название
    m_ingredientsTable->setItem(row, 1, new QTableWidgetItem(ingredient.name()));
    // Столбец 2 - Количество (отображаем как было введено, но храним в базовых единицах)
    QString quantityText = QString("%1 %2")
        .arg(baseQuantity, 0, 'f', 3)
        .arg(ingredient.baseUnit());
    m_ingredientsTable->setItem(row, 2, new QTableWidgetItem(quantityText));
    // Столбец 3 - Цена за единицу
    QString priceInfo = QString("%1 руб. / %2")
        .arg(ingredient.pricePerBaseUnit(), 0, 'f', 2)
        .arg(ingredient.baseUnit());
    m_ingredientsTable->setItem(row, 3, new QTableWidgetItem(priceInfo));
    
    // Сбрасываем поле количества
    m_quantitySpinBox->setValue(0.001);
}

double RecipeDialog::convertToBaseUnit(double value, const QString &fromUnit, const QString &toBaseUnit) const
{
    QString fromUnitLower = fromUnit.toLower();
    
    // Конвертация в килограммы
    if (toBaseUnit == "кг") {
        if (fromUnitLower == "кг" || fromUnitLower == "kg") {
            return value;
        } else if (fromUnitLower == "г" || fromUnitLower == "g") {
            return value / 1000.0;
        } else if (fromUnitLower == "мг" || fromUnitLower == "mg") {
            return value / 1000000.0;
        }
    }
    
    // Конвертация в литры
    if (toBaseUnit == "л") {
        if (fromUnitLower == "л" || fromUnitLower == "l") {
            return value;
        } else if (fromUnitLower == "мл" || fromUnitLower == "ml") {
            return value / 1000.0;
        }
    }
    
    // Для штук и других единиц возвращаем как есть
    return value;
}

void RecipeDialog::onRemoveIngredientClicked()
{
    int currentRow = m_ingredientsTable->currentRow();
    if (currentRow >= 0) {
        m_ingredientsTable->removeRow(currentRow);
    }
}

void RecipeDialog::onAccepted()
{
    if (m_nameEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Предупреждение", "Введите название торта.");
        return;
    }
    if (m_ingredientsTable->rowCount() == 0) {
        QMessageBox::warning(this, "Предупреждение", "Добавьте хотя бы один ингредиент.");
        return;
    }
    accept();
}

