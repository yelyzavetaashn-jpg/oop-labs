#ifndef SHAPEFACTORY_H
#define SHAPEFACTORY_H

#include <QString>
#include <QPoint>
#include <functional>
#include <QHash>

#include "shape.h"

// Фабрика для створення геометричних фігур
class ShapeFactory
{
public:
    using Creator = std::function<Shape*(QPoint, QPoint)>;

    // Реєстрація нового типу фігури
    static void registerType(int id, const QString &name, Creator creator);

    // Створення фігури за номером типу
    static Shape* create(int id, QPoint start, QPoint end);

    // Створення фігури за назвою типу
    static Shape* create(const QString &name, QPoint start, QPoint end);

    // Реєстрація стандартних типів фігур
    static void registerBuiltInShapes();

private:
    static QHash<int, Creator> creators;
    static QHash<QString, Creator> namedCreators;
};

#endif