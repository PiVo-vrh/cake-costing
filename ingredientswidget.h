#ifndef INGREDIENTSWIDGET_H
#define INGREDIENTSWIDGET_H

#include "datamanager.h"
#include "ingredientdialog.h"
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>

class IngredientsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit IngredientsWidget(DataManager *dataManager, QWidget *parent = nullptr);
    void refresh();

signals:
    void ingredientsChanged();

private slots:
    void onAddClicked();
    void onEditClicked();
    void onDeleteClicked();
    void onSearchTextChanged(const QString &text);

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

#endif // INGREDIENTSWIDGET_H

