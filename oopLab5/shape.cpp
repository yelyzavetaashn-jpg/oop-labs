
#include "shape.h"

// Конструктор: зберігає координати фігури
Shape::Shape(QPoint start, QPoint end)
    : startPoint(start), endPoint(end)
{
}

// Віртуальний деструктор базового класу
Shape::~Shape()
{
}

// Отримання початкових координат
QPoint Shape::getStartPoint() const
{
    return startPoint;
}

// Отримання кінцевих координат
QPoint Shape::getEndPoint() const
{
    return endPoint;
}
