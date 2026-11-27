
#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>
#include <QPoint>

// Базовий абстрактний клас геометричних фігур
class Shape
{
protected:
    // Початкова та кінцева точки фігури
    QPoint startPoint;
    QPoint endPoint;

public:
    // Конструктор класу
    Shape(QPoint start, QPoint end);

    // Віртуальний деструктор
    virtual ~Shape();

    // Абстрактний метод малювання фігури
    virtual void draw(QPainter &painter) const = 0;
};

#endif
