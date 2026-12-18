
#ifndef SHAPE_H
#define SHAPE_H

#include <QPainter>
#include <QPoint>
#include <QString>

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

    // Отримання назви типу фігури
    virtual QString typeName() const = 0;

    // Отримання початкових координат
    QPoint getStartPoint() const;

    // Отримання кінцевих координат
    QPoint getEndPoint() const;
};

#endif
