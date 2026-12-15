#include "cube.h"

// Конструктор каркасного куба
Cube::Cube(QPoint start, QPoint end)
    : Shape(start, end),
      Line(start, end),
      Rectangle(start, end)
{
}

// Малювання каркасного куба
void Cube::draw(QPainter &painter) const
{
    painter.setPen(QPen(Qt::black, 1));
    painter.setBrush(Qt::NoBrush);

    // Визначення розмірів
    int width = endPoint.x() - startPoint.x();
    int height = endPoint.y() - startPoint.y();

    int offset = qMin(qAbs(width), qAbs(height)) / 3;

    // Передня грань
    QRect front(
        startPoint.x(),
        startPoint.y(),
        width,
        height
    );

    // Задня грань
    QRect back(
        startPoint.x() + offset,
        startPoint.y() - offset,
        width,
        height
    );

    front = front.normalized();
    back = back.normalized();

    // Використання класу Rectangle
    Rectangle::drawFace(painter, front);
    Rectangle::drawFace(painter, back);

    // Використання класу Line
    Line::drawEdge(painter, front.topLeft(), back.topLeft());
    Line::drawEdge(painter, front.topRight(), back.topRight());
    Line::drawEdge(painter, front.bottomLeft(), back.bottomLeft());
    Line::drawEdge(painter, front.bottomRight(), back.bottomRight());
}