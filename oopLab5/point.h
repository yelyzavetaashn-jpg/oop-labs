#ifndef POINT_H
#define POINT_H

#include "shape.h"

// Клас крапки, успадкований від Shape
class Point : public Shape
{
public:
    // Конструктор крапки
    Point(QPoint start, QPoint end);

    // Власна реалізація малювання крапки
    void draw(QPainter &painter) const override;

    // Отримання назви типу фігури
    QString typeName() const override
    {
        return "Крапка";
    }
};

#endif