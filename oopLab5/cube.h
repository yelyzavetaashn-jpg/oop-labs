#ifndef CUBE_H
#define CUBE_H

#include "line.h"
#include "rectangle.h"

// Клас каркасного куба
class Cube : public Line, public Rectangle
{
public:
    // Конструктор куба
    Cube(QPoint start, QPoint end);

    // Малювання каркасного куба
    void draw(QPainter &painter) const override;

    // Отримання назви типу фігури
    QString typeName() const override
    {
        return "Каркасний куб";
    }
};

#endif