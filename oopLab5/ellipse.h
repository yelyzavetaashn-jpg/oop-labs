#ifndef ELLIPSE_H
#define ELLIPSE_H

#include "shape.h"

class Ellipse : virtual public Shape
{
public:
    Ellipse(QPoint start, QPoint end);

    // Малювання звичайного еліпса
    void draw(QPainter &painter) const override;

    // Малювання кружечка
    void drawAtPos(QPainter &painter, QPoint center) const;

    // Отримання назви типу фігури
    QString typeName() const override
    {
        return "Еліпс";
    }
};

#endif