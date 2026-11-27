
#include "point.h"

// Передавання координат базовому класу
Point::Point(QPoint start, QPoint end)
    : Shape(start, end)
{
}

// Малювання крапки чорного кольору
void Point::draw(QPainter &painter) const
{
    painter.setPen(Qt::black);
    painter.drawPoint(startPoint);
}
