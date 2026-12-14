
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

    // Побудова еліпса за двома протилежними кутами
QRect rect(startPoint, endPoint);
painter.drawEllipse(rect.normalized());
}
