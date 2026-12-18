
#include "line.h"

Line::Line(QPoint start, QPoint end)
    : Shape(start, end)
{
}

// Малювання звичайної лінії
void Line::draw(QPainter &painter) const
{
    painter.setPen(Qt::black);
    painter.drawLine(startPoint, endPoint);
}

// Малювання окремого ребра
void Line::drawAtPos(QPainter &painter, QPoint start, QPoint end) const
{
    painter.drawLine(start, end);
}
