
#include <QApplication>
#include "mainwindow.h"

// Точка входу в програму
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Динамічне створення головного вікна
    MyEditor *editor = new MyEditor;
    editor->show();

    // Запуск циклу обробки подій
    int result = app.exec();

    // Звільнення виділеної пам'яті
    delete editor;

    return result;
}
