#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"

// Клас прямокутника, успадкований від Shape
class Rectangle : public Shape
{
public:
    // Конструктор прямокутника
    Rectangle(QPoint start, QPoint end);

    // Власна реалізація малювання прямокутника
    void draw(QPainter &painter) const override;
};

#endif
