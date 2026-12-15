#include "linewithcircles.h"

// Конструктор лінії з кружечками
LineWithCircles::LineWithCircles(QPoint start, QPoint end)
    : Shape(start, end),
      Line(start, end),
      Ellipse(start, end)
{
}

// Малювання лінії з кружечками
void LineWithCircles::draw(QPainter &painter) const
{
    // Використання функціональності класу Line
    Line::draw(painter);

    // Використання функціональності класу Ellipse
    Ellipse::drawCircle(painter, startPoint);
    Ellipse::drawCircle(painter, endPoint);
}
