
#include <QApplication>
#include "mainwindow.h"
#include "shapefactory.h"

// Точка входу в програму
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Реєстрація стандартних типів геометричних фігур
ShapeFactory::registerBuiltInShapes();

    // Отримання єдиного екземпляра редактора
    MyEditor *editor = MyEditor::getInstance();
    editor->show();

    // Запуск циклу обробки подій
    int result = app.exec();

    // Знищення єдиного екземпляра
    MyEditor::destroyInstance();

    return result;
}
