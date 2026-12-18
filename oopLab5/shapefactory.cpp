#include "shapefactory.h"

#include "point.h"
#include "line.h"
#include "rectangle.h"
#include "ellipse.h"
#include "linewithcircles.h"
#include "cube.h"

// Сховища способів створення фігур
QHash<int, ShapeFactory::Creator> ShapeFactory::creators;
QHash<QString, ShapeFactory::Creator> ShapeFactory::namedCreators;

// Реєстрація нового типу фігури
void ShapeFactory::registerType(int id, const QString &name, Creator creator)
{
    creators[id] = creator;
    namedCreators[name] = creator;
}

// Створення фігури за номером
Shape* ShapeFactory::create(int id, QPoint start, QPoint end)
{
    if (!creators.contains(id))
        return nullptr;

    return creators[id](start, end);
}

// Створення фігури за назвою
Shape* ShapeFactory::create(const QString &name, QPoint start, QPoint end)
{
    if (!namedCreators.contains(name))
        return nullptr;

    return namedCreators[name](start, end);
}

// Реєстрація стандартних типів фігур
void ShapeFactory::registerBuiltInShapes()
{
    registerType(0, "Крапка",
        [](QPoint start, QPoint end) { return new Point(start, end); });

    registerType(1, "Лінія",
        [](QPoint start, QPoint end) { return new Line(start, end); });

    registerType(2, "Прямокутник",
        [](QPoint start, QPoint end) { return new Rectangle(start, end); });

    registerType(3, "Еліпс",
        [](QPoint start, QPoint end) { return new Ellipse(start, end); });

    registerType(4, "Лінія з кружечками",
        [](QPoint start, QPoint end) { return new LineWithCircles(start, end); });

    registerType(5, "Каркасний куб",
        [](QPoint start, QPoint end) { return new Cube(start, end); });
}