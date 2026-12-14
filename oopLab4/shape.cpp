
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
