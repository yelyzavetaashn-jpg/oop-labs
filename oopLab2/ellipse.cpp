
#include "ellipse.h"
#include <QRect>
#include <QColor>

// Передавання координат базовому класу
Ellipse::Ellipse(QPoint start, QPoint end)
    : Shape(start, end)
{
}

// Малювання еліпса з помаранчевим заповненням
void Ellipse::draw(QPainter &painter) const
{
    painter.setPen(Qt::black);
    painter.setBrush(QColor(255, 165, 0));

    // Обчислення меж еліпса від центру до кута
    int dx = endPoint.x() - startPoint.x();
    int dy = endPoint.y() - startPoint.y();

    QRect rect(
        startPoint.x() - qAbs(dx),
        startPoint.y() - qAbs(dy),
        2 * qAbs(dx),
        2 * qAbs(dy)
    );

    painter.drawEllipse(rect);
}
