#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QTabWidget>
#include <QVBoxLayout>
#include <QLabel>
#include <QFile>
#include <QApplication>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    setWindowTitle("Расчет себестоимости тортов");
    
    // Загрузка стилей
    loadStyles();

    m_dataManager = new DataManager();

    // Создание вкладок
    QTabWidget *tabWidget = new QTabWidget(this);
    setCentralWidget(tabWidget);

    // Вкладка ингредиентов
    m_ingredientsWidget = new IngredientsWidget(m_dataManager, this);
    connect(m_ingredientsWidget, &IngredientsWidget::ingredientsChanged, this, &MainWindow::onIngredientsChanged);
    tabWidget->addTab(m_ingredientsWidget, "Ингредиенты");

    // Вкладка рецептов
    m_recipesWidget = new RecipesWidget(m_dataManager, this);
    connect(m_recipesWidget, &RecipesWidget::recipeSelected, this, &MainWindow::onRecipeSelectedFromList);
    connect(m_recipesWidget, &RecipesWidget::recipesChanged, this, &MainWindow::onRecipesChanged);
    connect(m_ingredientsWidget, &IngredientsWidget::ingredientsChanged, m_recipesWidget, &RecipesWidget::refresh);
    tabWidget->addTab(m_recipesWidget, "Рецепты");

    // Вкладка расчета себестоимости
    m_costCalculationWidget = new CostCalculationWidget(m_dataManager, this);
    connect(m_recipesWidget, &RecipesWidget::recipesChanged, m_costCalculationWidget, &CostCalculationWidget::refreshRecipes);
    connect(m_ingredientsWidget, &IngredientsWidget::ingredientsChanged, m_costCalculationWidget, &CostCalculationWidget::refreshRecipes);
    tabWidget->addTab(m_costCalculationWidget, "Расчет себестоимости");
}

MainWindow::~MainWindow()
{
    delete m_dataManager;
    delete ui;
}

void MainWindow::onIngredientsChanged()
{
    // Обновление списков после изменения ингредиентов
    if (m_recipesWidget) {
        m_recipesWidget->refresh();
    }
    if (m_costCalculationWidget) {
        m_costCalculationWidget->refreshRecipes();
    }
}

void MainWindow::onRecipesChanged()
{
    // Обновление расчета после изменения рецептов
    if (m_costCalculationWidget) {
        m_costCalculationWidget->refreshRecipes();
    }
}

void MainWindow::onRecipeSelectedFromList(int recipeId)
{
    // Переключение на вкладку расчета и выбор рецепта
    QTabWidget *tabWidget = qobject_cast<QTabWidget*>(centralWidget());
    if (tabWidget) {
        tabWidget->setCurrentIndex(2); // Вкладка расчета
        if (m_costCalculationWidget) {
            m_costCalculationWidget->onRecipeSelected(recipeId);
        }
    }
}

void MainWindow::loadStyles()
{
    // Пробуем загрузить из текущей директории (рядом с исполняемым файлом)
    QFile localStyleFile("styles.qss");
    if (localStyleFile.open(QFile::ReadOnly)) {
        QString style = QLatin1String(localStyleFile.readAll());
        qApp->setStyleSheet(style);
        localStyleFile.close();
    } else {
        // Если файл не найден, пробуем загрузить из директории проекта
        QFile projectStyleFile(QApplication::applicationDirPath() + "/styles.qss");
        if (projectStyleFile.open(QFile::ReadOnly)) {
            QString style = QLatin1String(projectStyleFile.readAll());
            qApp->setStyleSheet(style);
            projectStyleFile.close();
        }
    }
}
