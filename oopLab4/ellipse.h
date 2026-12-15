
#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "shape.h"

class Ellipse : virtual public Shape
{
public:
    Ellipse(QPoint start, QPoint end);

    // Малювання звичайного еліпса
    void draw(QPainter &painter) const override;

    // Малювання кружечка
    void drawCircle(QPainter &painter, QPoint center) const;
};

#endif