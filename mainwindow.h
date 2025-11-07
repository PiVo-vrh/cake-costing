#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "datamanager.h"
#include "ingredientswidget.h"
#include "recipeswidget.h"
#include "costcalculationwidget.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onIngredientsChanged();
    void onRecipesChanged();
    void onRecipeSelectedFromList(int recipeId);

private:
    void loadStyles();

    Ui::MainWindow *ui;
    DataManager *m_dataManager;
    IngredientsWidget *m_ingredientsWidget;
    RecipesWidget *m_recipesWidget;
    CostCalculationWidget *m_costCalculationWidget;
};
#endif // MAINWINDOW_H
