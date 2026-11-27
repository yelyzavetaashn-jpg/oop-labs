
#include <QApplication>
#include "mainwindow.h"

// Точка входу в програму
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Створення головного вікна
    MainWindow window;
    window.show();

    // Запуск циклу обробки подій
    return app.exec();
}
