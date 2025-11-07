#include "recipeswidget.h"
#include <QHeaderView>
#include <QMessageBox>
#include <QTableWidgetItem>

RecipesWidget::RecipesWidget(DataManager *dataManager, QWidget *parent)
    : QWidget(parent), m_dataManager(dataManager)
{
    setupUI();
    refresh();
}

void RecipesWidget::setupUI()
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
    m_searchEdit->setPlaceholderText("Введите название торта...");
    m_searchEdit->setMinimumHeight(30);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &RecipesWidget::onSearchTextChanged);
    searchLayout->addWidget(m_searchEdit);
    mainLayout->addLayout(searchLayout);

    // Таблица
    m_table = new QTableWidget(this);
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"ID", "Название", "Описание", "Ингредиентов"});
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->horizontalHeader()->setStretchLastSection(true);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, &RecipesWidget::onTableItemDoubleClicked);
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

    connect(m_addButton, &QPushButton::clicked, this, &RecipesWidget::onAddClicked);
    connect(m_editButton, &QPushButton::clicked, this, &RecipesWidget::onEditClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &RecipesWidget::onDeleteClicked);

    buttonLayout->addWidget(m_addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);
}

void RecipesWidget::refresh()
{
    populateTable();
}

void RecipesWidget::populateTable()
{
    m_table->setRowCount(0);
    QList<Recipe> recipes = m_dataManager->recipes();

    for (const auto &recipe : recipes) {
        int row = m_table->rowCount();
        m_table->insertRow(row);

        m_table->setItem(row, 0, new QTableWidgetItem(QString::number(recipe.id())));
        m_table->setItem(row, 1, new QTableWidgetItem(recipe.name()));
        m_table->setItem(row, 2, new QTableWidgetItem(recipe.description()));
        m_table->setItem(row, 3, new QTableWidgetItem(QString::number(recipe.items().size())));
    }
}

void RecipesWidget::filterTable(const QString &filter)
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

void RecipesWidget::onAddClicked()
{
    RecipeDialog dialog(m_dataManager, this);
    if (dialog.exec() == QDialog::Accepted) {
        Recipe recipe = dialog.getRecipe();
        recipe.setId(m_dataManager->nextRecipeId());
        m_dataManager->addRecipe(recipe);
        refresh();
        emit recipesChanged();
    }
}

void RecipesWidget::onEditClicked()
{
    int currentRow = m_table->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите рецепт для редактирования.");
        return;
    }

    int id = m_table->item(currentRow, 0)->text().toInt();
    Recipe recipe = m_dataManager->findRecipe(id);

    RecipeDialog dialog(m_dataManager, this);
    dialog.setRecipe(recipe);
    if (dialog.exec() == QDialog::Accepted) {
        Recipe updatedRecipe = dialog.getRecipe();
        m_dataManager->updateRecipe(updatedRecipe);
        refresh();
        emit recipeSelected(updatedRecipe.id());
        emit recipesChanged();
    }
}

void RecipesWidget::onDeleteClicked()
{
    int currentRow = m_table->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "Предупреждение", "Выберите рецепт для удаления.");
        return;
    }

    int id = m_table->item(currentRow, 0)->text().toInt();
    QString name = m_table->item(currentRow, 1)->text();

    int ret = QMessageBox::question(this, "Подтверждение",
                                    QString("Вы уверены, что хотите удалить рецепт \"%1\"?").arg(name),
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        m_dataManager->removeRecipe(id);
        refresh();
        emit recipesChanged();
    }
}

void RecipesWidget::onSearchTextChanged(const QString &text)
{
    filterTable(text);
}

void RecipesWidget::onTableItemDoubleClicked(int row, int column)
{
    Q_UNUSED(column);
    int id = m_table->item(row, 0)->text().toInt();
    emit recipeSelected(id);
}

