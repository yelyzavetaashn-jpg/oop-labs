
#include "mytable.h"

#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QPushButton>
#include <QAbstractItemView>

// Конструктор вікна таблиці
MyTable::MyTable(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Таблиця геометричних фігур");
    resize(650, 350);

    table = new QTableWidget(this);

    // Налаштування стовпців
    table->setColumnCount(5);
    table->setHorizontalHeaderLabels(
        {"№", "Тип фігури", "X1; Y1", "X2; Y2", "Координати"}
    );

    table->horizontalHeader()->setSectionResizeMode(
        QHeaderView::Stretch
    );

    // Вибір цілих рядків
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Кнопка видалення
    QPushButton *deleteButton =
        new QPushButton("Видалити вибрану фігуру", this);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addWidget(table);
    layout->addWidget(deleteButton);

    // Повідомлення про вибір рядка
    connect(table, &QTableWidget::cellClicked,
            this, [this](int row, int)
    {
        if (onRowSelected)
            onRowSelected(row);
    });

    // Видалення вибраного об'єкта
    connect(deleteButton, &QPushButton::clicked,
            this, &MyTable::deleteSelectedRow);
}

// Оновлення даних таблиці
void MyTable::updateTable(const QStringList &shapes)
{
    table->setRowCount(0);

    for (int i = 0; i < shapes.size(); i++)
    {
        QStringList data = shapes[i].split(';');

        int row = table->rowCount();
        table->insertRow(row);

        table->setItem(row, 0,
            new QTableWidgetItem(QString::number(i + 1)));

        table->setItem(row, 1,
            new QTableWidgetItem(data.value(0)));

        table->setItem(row, 2,
            new QTableWidgetItem(data.value(1) + "; " + data.value(2)));

        table->setItem(row, 3,
            new QTableWidgetItem(data.value(3) + "; " + data.value(4)));

        table->setItem(row, 4,
            new QTableWidgetItem("Фігура " + QString::number(i + 1)));
    }
}

// Встановлення callback вибору
void MyTable::setOnRowSelected(std::function<void(int)> callback)
{
    onRowSelected = callback;
}

// Встановлення callback видалення
void MyTable::setOnDeleteRequested(std::function<void(int)> callback)
{
    onDeleteRequested = callback;
}

// Видалення вибраного рядка
void MyTable::deleteSelectedRow()
{
    int row = table->currentRow();

    if (row >= 0 && onDeleteRequested)
        onDeleteRequested(row);
}
