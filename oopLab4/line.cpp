
#include "line.h"

// Передавання координат базовому класу
Line::Line(QPoint start, QPoint end)
    : Shape(start, end)
{
}

// Малювання суцільної чорної лінії
void Line::draw(QPainter &painter) const
{
    painter.setPen(Qt::black);
    painter.drawLine(startPoint, endPoint);
}
