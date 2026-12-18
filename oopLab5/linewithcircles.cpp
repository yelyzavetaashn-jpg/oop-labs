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
    // Малювання лінії через метод базового класу
    Line::drawAtPos(painter, startPoint, endPoint);

    // Малювання кружечків на кінцях лінії
    Ellipse::drawAtPos(painter, startPoint);
    Ellipse::drawAtPos(painter, endPoint);
}