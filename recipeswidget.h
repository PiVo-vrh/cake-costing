#ifndef RECIPESWIDGET_H
#define RECIPESWIDGET_H

#include "datamanager.h"
#include "recipedialog.h"
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

class RecipesWidget : public QWidget
{
    Q_OBJECT

public:
    explicit RecipesWidget(DataManager *dataManager, QWidget *parent = nullptr);
    void refresh();

signals:
    void recipeSelected(int recipeId);
    void recipesChanged();

private slots:
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearchTextChanged(const QString &text);
    void onTableItemDoubleClicked(int row, int column);

private:
    void setupUI();
    void populateTable();
    void filterTable(const QString &filter);

    DataManager *m_dataManager;
    QTableWidget *m_table;
    QPushButton *m_addButton;
    QPushButton *m_editButton;
    QPushButton *m_deleteButton;
    QLineEdit *m_searchEdit;
};

#endif // RECIPESWIDGET_H

