
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class DrawingWidget;
class MyTable;

// Головний клас графічного редактора
class MyEditor : public QMainWindow
{
public:
    // Отримання єдиного екземпляра редактора
    static MyEditor* getInstance();

    // Знищення єдиного екземпляра редактора
    static void destroyInstance();

    // Заборона копіювання
    MyEditor(const MyEditor&) = delete;
    MyEditor& operator=(const MyEditor&) = delete;

private:
    // Приватний конструктор
    explicit MyEditor(QWidget *parent = nullptr);

    // Єдиний екземпляр класу
    static MyEditor* instance;

    DrawingWidget *drawingWidget;

    // Вікно таблиці об'єктів
MyTable *myTable;
    
};

#endif
