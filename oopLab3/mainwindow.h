
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

// Попереднє оголошення класу робочої області
class DrawingWidget;

// Головне вікно графічного редактора
class MainWindow : public QMainWindow
{
public:
    // Конструктор головного вікна
    explicit MainWindow(QWidget *parent = nullptr);

private:
    // Вказівник на робочу область редактора
    DrawingWidget *drawingWidget;
};

#endif

