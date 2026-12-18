
#include "rectangle.h"

// Конструктор прямокутника
Rectangle::Rectangle(QPoint start, QPoint end)
    : Shape(start, end)
{
}

// Малювання звичайного прямокутника
void Rectangle::draw(QPainter &painter) const
{
    painter.setPen(Qt::black);
    painter.setBrush(Qt::NoBrush);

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

// Малювання окремої грані
void Rectangle::drawAtPos(QPainter &painter, const QRect &rect) const
{
    painter.drawRect(rect);
}