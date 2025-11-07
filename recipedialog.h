#ifndef RECIPEDIALOG_H
#define RECIPEDIALOG_H

#include "recipe.h"
#include "recipeitem.h"
#include "ingredient.h"
#include "datamanager.h"
#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QHBoxLayout>

class RecipeDialog : public QDialog
{
    Q_OBJECT

public:
    explicit RecipeDialog(DataManager *dataManager, QWidget *parent = nullptr);
    void setRecipe(const Recipe &recipe);
    Recipe getRecipe() const;

private slots:
    void onAddIngredientClicked();
    void onRemoveIngredientClicked();
    void onAccepted();
    void onIngredientSelectionChanged();

private:
    void setupUI();
    void populateIngredientsTable();
    double convertToBaseUnit(double value, const QString &fromUnit, const QString &toBaseUnit) const;

    DataManager *m_dataManager;
    QLineEdit *m_nameEdit;
    QTextEdit *m_descriptionEdit;
    QDoubleSpinBox *m_outputSpinBox;
    QComboBox *m_outputUnitComboBox;
    QDoubleSpinBox *m_overheadSpinBox;
    QTableWidget *m_ingredientsTable;
    QComboBox *m_ingredientComboBox;
    QDoubleSpinBox *m_quantitySpinBox;
    QComboBox *m_quantityUnitComboBox;
    int m_id;
};

#endif // RECIPEDIALOG_H

