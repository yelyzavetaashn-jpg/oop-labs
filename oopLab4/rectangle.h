#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"
#include <QRect>

class Rectangle : virtual public Shape
{
public:
    Rectangle(QPoint start, QPoint end);

    void draw(QPainter &painter) const override;

    // Малювання окремої грані
    void drawFace(QPainter &painter, const QRect &rect) const;
};

#endif
