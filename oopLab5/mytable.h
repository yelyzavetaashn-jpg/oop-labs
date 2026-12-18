#ifndef MYTABLE_H
#define MYTABLE_H

#include <QDialog>
#include <QStringList>
#include <functional>

class QTableWidget;

// Вікно таблиці геометричних фігур
class MyTable : public QDialog
{
public:
    explicit MyTable(QWidget *parent = nullptr);

    // Оновлення даних таблиці
    void updateTable(const QStringList &shapes);

    // Callback для вибору рядка
    void setOnRowSelected(std::function<void(int)> callback);

    // Callback для видалення об'єкта
    void setOnDeleteRequested(std::function<void(int)> callback);

private:
    QTableWidget *table;

    std::function<void(int)> onRowSelected;
    std::function<void(int)> onDeleteRequested;

    // Видалення вибраного рядка
    void deleteSelectedRow();
};

#endif