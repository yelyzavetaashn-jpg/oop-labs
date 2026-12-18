#ifndef LINEWITHCIRCLES_H
#define LINEWITHCIRCLES_H

#include "line.h"
#include "ellipse.h"

// Лінія з кружечками на кінцях
class LineWithCircles : public Line, public Ellipse
{
public:
    // Конструктор
    LineWithCircles(QPoint start, QPoint end);

    // Малювання лінії з кружечками
    void draw(QPainter &painter) const override;

    // Отримання назви типу фігури
    QString typeName() const override
    {
        return "Лінія з кружечками";
    }
};

#endif