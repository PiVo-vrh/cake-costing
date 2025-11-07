#include "ingredientdialog.h"
#include <QDialogButtonBox>
#include <QHBoxLayout>
#include "ingredient.h"

IngredientDialog::IngredientDialog(QWidget *parent)
    : QDialog(parent), m_id(0), m_pricePerUnitLabel(nullptr)
{
    setupUI();
    setWindowTitle("Добавить ингредиент");
}

void IngredientDialog::setupUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(15);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QFormLayout *formLayout = new QFormLayout();
    formLayout->setSpacing(12);
    formLayout->setLabelAlignment(Qt::AlignRight);

    QLabel *nameLabel = new QLabel("Название:", this);
    nameLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_nameEdit = new QLineEdit(this);
    m_nameEdit->setMinimumHeight(30);
    formLayout->addRow(nameLabel, m_nameEdit);

    // Количество в упаковке
    QLabel *quantityLabel = new QLabel("Количество в упаковке:", this);
    quantityLabel->setStyleSheet("font-weight: bold; color: #555;");
    QHBoxLayout *quantityLayout = new QHBoxLayout();
    quantityLayout->setSpacing(5);
    m_packageQuantitySpinBox = new QDoubleSpinBox(this);
    m_packageQuantitySpinBox->setMinimum(0.001);
    m_packageQuantitySpinBox->setMaximum(1000000.0);
    m_packageQuantitySpinBox->setDecimals(3);
    m_packageQuantitySpinBox->setMinimumHeight(30);
    m_packageQuantitySpinBox->setMinimumWidth(100);
    
    m_packageUnitComboBox = new QComboBox(this);
    m_packageUnitComboBox->setEditable(true);
    m_packageUnitComboBox->setMinimumHeight(30);
    m_packageUnitComboBox->setMinimumWidth(80);
    m_packageUnitComboBox->addItems({"г", "кг", "мл", "л", "шт"});
    m_packageUnitComboBox->setCurrentText("г");
    
    quantityLayout->addWidget(m_packageQuantitySpinBox);
    quantityLayout->addWidget(m_packageUnitComboBox);
    quantityLayout->addStretch();
    
    formLayout->addRow(quantityLabel, quantityLayout);

    // Цена пачки
    QLabel *priceLabel = new QLabel("Цена пачки:", this);
    priceLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_packagePriceSpinBox = new QDoubleSpinBox(this);
    m_packagePriceSpinBox->setMinimum(0.0);
    m_packagePriceSpinBox->setMaximum(1000000.0);
    m_packagePriceSpinBox->setDecimals(2);
    m_packagePriceSpinBox->setSuffix(" руб.");
    m_packagePriceSpinBox->setMinimumHeight(30);
    formLayout->addRow(priceLabel, m_packagePriceSpinBox);

    // Показываем рассчитанную цену за единицу
    m_pricePerUnitLabel = new QLabel("", this);
    m_pricePerUnitLabel->setStyleSheet("color: #2196F3; font-style: italic; padding-left: 5px;");
    formLayout->addRow("", m_pricePerUnitLabel);
    
    // Подключаем сигналы для автоматического пересчета
    connect(m_packageQuantitySpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &IngredientDialog::updatePricePerUnit);
    connect(m_packageUnitComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &IngredientDialog::updatePricePerUnit);
    connect(m_packagePriceSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &IngredientDialog::updatePricePerUnit);
    
    updatePricePerUnit();

    QLabel *categoryLabel = new QLabel("Категория:", this);
    categoryLabel->setStyleSheet("font-weight: bold; color: #555;");
    m_categoryEdit = new QLineEdit(this);
    m_categoryEdit->setMinimumHeight(30);
    formLayout->addRow(categoryLabel, m_categoryEdit);

    mainLayout->addLayout(formLayout);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttonBox, &QDialogButtonBox::accepted, this, &IngredientDialog::onAccepted);
    connect(buttonBox, &QDialogButtonBox::rejected, this, &QDialog::reject);

    mainLayout->addWidget(buttonBox);
}

void IngredientDialog::setIngredient(const Ingredient &ingredient)
{
    m_id = ingredient.id();
    m_nameEdit->setText(ingredient.name());
    m_packageQuantitySpinBox->setValue(ingredient.packageQuantity());
    m_packageUnitComboBox->setCurrentText(ingredient.packageUnit());
    m_packagePriceSpinBox->setValue(ingredient.packagePrice());
    m_categoryEdit->setText(ingredient.category());
    setWindowTitle("Редактировать ингредиент");
    updatePricePerUnit();
}

Ingredient IngredientDialog::getIngredient() const
{
    Ingredient ingredient(m_id,
                         m_nameEdit->text(),
                         m_packagePriceSpinBox->value(),
                         m_packageQuantitySpinBox->value(),
                         m_packageUnitComboBox->currentText(),
                         m_categoryEdit->text());
    return ingredient;
}

void IngredientDialog::updatePricePerUnit()
{
    if (!m_pricePerUnitLabel) return;
    
    double quantity = m_packageQuantitySpinBox->value();
    double price = m_packagePriceSpinBox->value();
    QString unit = m_packageUnitComboBox->currentText();
    
    if (quantity > 0 && price > 0) {
        Ingredient temp(0, "", price, quantity, unit, "");
        double pricePerUnit = temp.pricePerBaseUnit();
        QString baseUnit = temp.baseUnit();
        m_pricePerUnitLabel->setText(
            QString("Цена за %1: %2 руб.").arg(baseUnit).arg(pricePerUnit, 0, 'f', 2)
        );
    } else {
        m_pricePerUnitLabel->setText("");
    }
}

void IngredientDialog::onAccepted()
{
    if (m_nameEdit->text().isEmpty()) {
        return;
    }
    accept();
}

