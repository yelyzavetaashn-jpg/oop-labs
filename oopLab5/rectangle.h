#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"
#include <QRect>

class Rectangle : virtual public Shape
{
public:
    Rectangle(QPoint start, QPoint end);

    void draw(QPainter &painter) const override;

    // Малювання окремої грані
    void drawAtPos(QPainter &painter, const QRect &rect) const;

    // Отримання назви типу фігури
    QString typeName() const override
    {
        return "Прямокутник";
    }
};

#endif