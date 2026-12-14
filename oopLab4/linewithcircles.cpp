
#include "linewithcircles.h"

// Конструктор лінії з кружечками
LineWithCircles::LineWithCircles(QPoint start, QPoint end)
    : Shape(start, end),
      Line(start, end),
      Ellipse(start, end)
{
}

// Малювання лінії з кружечками на кінцях
void LineWithCircles::draw(QPainter &painter) const
{
    // Малювання основної лінії
    Line::draw(painter);

    // Налаштування чорного контуру та білої заливки
    painter.setPen(Qt::black);
    painter.setBrush(Qt::white);

    // Кружечок на початку лінії
    painter.drawEllipse(startPoint.x() - 5,
                        startPoint.y() - 5, 10, 10);

    // Кружечок у кінці лінії
    painter.drawEllipse(endPoint.x() - 5,
                        endPoint.y() - 5, 10, 10);
}
