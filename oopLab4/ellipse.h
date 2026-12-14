
#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "shape.h"

// Клас еліпса, успадкований від Shape
class Ellipse : virtual public Shape
{
public:
    // Конструктор еліпса
    Ellipse(QPoint start, QPoint end);

    // Власна реалізація малювання еліпса
    void draw(QPainter &painter) const override;
};

#endif
