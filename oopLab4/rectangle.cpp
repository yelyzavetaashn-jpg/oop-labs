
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

   // Обчислення розмірів прямокутника від центра до кута
int dx = endPoint.x() - startPoint.x();
int dy = endPoint.y() - startPoint.y();

QRect rect(
    startPoint.x() - qAbs(dx),
    startPoint.y() - qAbs(dy),
    2 * qAbs(dx),
    2 * qAbs(dy)
);

painter.drawRect(rect);
}
