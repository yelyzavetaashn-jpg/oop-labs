
#include "rectangle.h"
#include <QRect>

// Передавання координат базовому класу
Rectangle::Rectangle(QPoint start, QPoint end)
    : Shape(start, end)
{
}

// Малювання прямокутника без заповнення
void Rectangle::draw(QPainter &painter) const
{
    painter.setPen(Qt::black);
    painter.setBrush(Qt::NoBrush);

    // Нормалізація координат для правильного прямокутника
    QRect rect(startPoint, endPoint);
    painter.drawRect(rect.normalized());
}
