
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

    // Визначення розмірів передньої грані
    int width = endPoint.x() - startPoint.x();
    int height = endPoint.y() - startPoint.y();

    // Зміщення задньої грані
    int offset = qMin(qAbs(width), qAbs(height)) / 3;

    // Передній квадрат
    QRect front(
        startPoint.x(),
        startPoint.y(),
        width,
        height
    );

    // Задній квадрат
    QRect back(
        startPoint.x() + offset,
        startPoint.y() - offset,
        width,
        height
    );

    // Нормалізація прямокутників
    front = front.normalized();
    back = back.normalized();

    // Малювання двох граней
    painter.drawRect(front);
    painter.drawRect(back);

    // З'єднання відповідних кутів
    painter.drawLine(front.topLeft(), back.topLeft());
    painter.drawLine(front.topRight(), back.topRight());
    painter.drawLine(front.bottomLeft(), back.bottomLeft());
    painter.drawLine(front.bottomRight(), back.bottomRight());
}
