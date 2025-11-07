#include "ingredientswidget.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

IngredientsWidget::IngredientsWidget(DataManager *dataManager, QWidget *parent)
    : QWidget(parent), m_dataManager(dataManager)
{
    setupUI();
    refresh();
}

void IngredientsWidget::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(10);
    mainLayout->setContentsMargins(15, 15, 15, 15);

    // Поиск
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->setSpacing(10);
    QLabel *searchLabel = new QLabel("Поиск:", this);
    searchLabel->setStyleSheet("font-weight: bold; color: #555;");
    searchLayout->addWidget(searchLabel);
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText("Введите название ингредиента...");
    m_searchEdit->setMinimumHeight(30);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &IngredientsWidget::onSearchTextChanged);
    searchLayout->addWidget(m_searchEdit);
    mainLayout->addLayout(searchLayout);

    // Таблица
    m_table = new QTableWidget(this);
    m_table->setColumnCount(5);
    m_table->setHorizontalHeaderLabels({"ID", "Название", "Упаковка", "Цена за ед.", "Категория"});
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setStretchLastSection(true);
    mainLayout->addWidget(m_table);

    // Кнопки
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(10);
    m_addButton = new QPushButton("➕ Добавить", this);
    m_addButton->setMinimumHeight(35);
    m_editButton = new QPushButton("✏️ Редактировать", this);
    m_editButton->setMinimumHeight(35);
    m_deleteButton = new QPushButton("🗑️ Удалить", this);
    m_deleteButton->setMinimumHeight(35);
    m_deleteButton->setStyleSheet(
        "QPushButton { background-color: #f44336; }"
        "QPushButton:hover { background-color: #da190b; }"
        "QPushButton:pressed { background-color: #b71c1c; }"
    );

    connect(m_addButton, &QPushButton::clicked, this, &IngredientsWidget::onAddClicked);
    connect(m_editButton, &QPushButton::clicked, this, &IngredientsWidget::onEditClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &IngredientsWidget::onDeleteClicked);

    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);
}

void IngredientsWidget::refresh()
{
    populateTable();
}

void IngredientsWidget::populateTable()
{
    m_table->setRowCount(0);
    QList<Ingredient> ingredients = m_dataManager->ingredients();

    for (const auto &ingredient : ingredients) {
        int row = m_table->rowCount();
        m_table->insertRow(row);

        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(ingredient.id())));
        m_table->setItem(row, 1, new QTableWidgetItem(ingredient.name()));
        
        // Показываем информацию о пачке и цену за единицу
        QString packageInfo = QString("%1 %2 / %3 руб.")
            .arg(ingredient.packageQuantity(), 0, 'f', 3)
            .arg(ingredient.packageUnit())
            .arg(ingredient.packagePrice(), 0, 'f', 2);
        m_table->setItem(row, 2, new QTableWidgetItem(packageInfo));
        
        QString pricePerUnit = QString("%1 руб. / %2")
            .arg(ingredient.pricePerBaseUnit(), 0, 'f', 2)
            .arg(ingredient.baseUnit());
        m_table->setItem(row, 3, new QTableWidgetItem(pricePerUnit));
        
        m_table->setItem(row, 4, new QTableWidgetItem(ingredient.category()));
    }
}

void IngredientsWidget::filterTable(const QString &filter)
{
    for (int i = 0; i < m_table->rowCount(); ++i) {
        bool match = filter.isEmpty();
        if (!match) {
            QString name = m_table->item(i, 1)->text();
            match = name.contains(filter, Qt::CaseInsensitive);
        }
        m_table->setRowHidden(i, !match);
    }
}

void IngredientsWidget::onAddClicked()
{
    IngredientDialog dialog(this);
    if (dialog.exec() == QDialog::Accepted) {
        Ingredient ingredient = dialog.getIngredient();
        ingredient.setId(m_dataManager->nextIngredientId());
        m_dataManager->addIngredient(ingredient);
        refresh();
        emit ingredientsChanged();
    }
}

void IngredientsWidget::onEditClicked()
{
    int currentRow = m_table->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите ингредиент для редактирования.");
        return;
    }

    int id = m_table->item(currentRow, 0)->text().toInt();
    Ingredient ingredient = m_dataManager->findIngredient(id);

    IngredientDialog dialog(this);
    dialog.setIngredient(ingredient);
    if (dialog.exec() == QDialog::Accepted) {
        Ingredient updatedIngredient = dialog.getIngredient();
        m_dataManager->updateIngredient(updatedIngredient);
        refresh();
        emit ingredientsChanged();
    }
}

void IngredientsWidget::onDeleteClicked()
{
    int currentRow = m_table->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите ингредиент для удаления.");
        return;
    }

    int id = m_table->item(currentRow, 0)->text().toInt();
    QString name = m_table->item(currentRow, 1)->text();

    int ret = QMessageBox::question(this, "Подтверждение",
                                    QString("Вы уверены, что хотите удалить ингредиент \"%1\"?").arg(name),
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        m_dataManager->removeIngredient(id);
        refresh();
        emit ingredientsChanged();
    }
}

void IngredientsWidget::onSearchTextChanged(const QString &text)
{
    filterTable(text);
}

