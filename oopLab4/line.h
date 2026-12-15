
#ifndef LINE_H
#define LINE_H

#include "shape.h"

class Line : virtual public Shape
{
public:
    Line(QPoint start, QPoint end);

    void draw(QPainter &painter) const override;

    // Малювання окремого ребра
    void drawEdge(QPainter &painter, QPoint start, QPoint end) const;
};

#endif