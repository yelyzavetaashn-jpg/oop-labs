
#ifndef LINE_H
#define LINE_H

#include "shape.h"

// Клас лінії, успадкований від Shape
class Line : virtual public Shape
{
public:
    // Конструктор лінії
    Line(QPoint start, QPoint end);

    // Власна реалізація малювання лінії
    void draw(QPainter &painter) const override;
};

#endif
