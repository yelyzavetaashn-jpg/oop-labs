
#ifndef DRAWINGWIDGET_H
#define DRAWINGWIDGET_H

#include <QWidget>
#include "shape.h"

// Клас робочої області графічного редактора
class DrawingWidget : public QWidget
{

private:
    // Статичний масив на 128 вказівників на фігури
    Shape *pcshape[128];

    // Кількість уже створених фігур
    int shapeCount;

    // Поточний тип фігури для малювання
    int currentShape;

    // Координати початку та кінця малювання
    QPoint startPoint;
    QPoint endPoint;

    // Стан малювання мишкою
    bool drawing;

protected:
    // Малювання всіх фігур та гумового сліду
    void paintEvent(QPaintEvent *event) override;

    // Обробка натискання кнопки миші
    void mousePressEvent(QMouseEvent *event) override;

    // Обробка руху миші
    void mouseMoveEvent(QMouseEvent *event) override;

    // Обробка відпускання кнопки миші
    void mouseReleaseEvent(QMouseEvent *event) override;

public:
    // Конструктор робочої області
    explicit DrawingWidget(QWidget *parent = nullptr);

    // Деструктор для звільнення пам'яті
    ~DrawingWidget();

    // Вибір типу фігури
    void setCurrentShape(int shapeType);
};

#endif
