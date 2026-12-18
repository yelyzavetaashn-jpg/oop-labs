
#ifndef DRAWINGWIDGET_H
#define DRAWINGWIDGET_H

#include <QWidget>
#include "shape.h"
#include <QStringList>
#include <functional>

// Клас робочої області графічного редактора
class DrawingWidget : public QWidget
{

private:
    // Статичний масив на 129 вказівників на фігури
    Shape *pcshape[129];

    // Кількість уже створених фігур
    int shapeCount;

    // Індекс виділеної фігури (-1 — нічого не вибрано)
int selectedIndex;

    // Поточний тип фігури для малювання
    int currentShape;

    // Координати початку та кінця малювання
    QPoint startPoint;
    QPoint endPoint;

    // Стан малювання мишкою
    bool drawing;

    // Малювання всіх фігур та гумового сліду
    void paintEvent(QPaintEvent *event) override;

    // Обробка натискання кнопки миші
    void mousePressEvent(QMouseEvent *event) override;

    // Обробка руху миші
    void mouseMoveEvent(QMouseEvent *event) override;

    // Обробка відпускання кнопки миші
    void mouseReleaseEvent(QMouseEvent *event) override;

    std::function<void()> onShapesChanged;

public:
    // Конструктор робочої області
    explicit DrawingWidget(QWidget *parent = nullptr);

    // Деструктор для звільнення пам'яті
    ~DrawingWidget();

    // Вибір типу фігури
    void setCurrentShape(int shapeType);

    // Отримання інформації про всі фігури для таблиці
QStringList getShapesInfo() const;

// Виділення фігури за індексом
void selectShape(int index);

// Видалення фігури за індексом
void deleteShape(int index);

// Встановлення callback для повідомлення про зміну фігур
void setOnShapesChanged(std::function<void()> callback);

// Збереження фігур у файл
bool saveToFile(const QString &fileName) const;

// Завантаження фігур із файлу
bool loadFromFile(const QString &fileName);

};

#endif
