
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class DrawingWidget;

// Головний клас графічного редактора
class MyEditor : public QMainWindow
{
public:
    explicit MyEditor(QWidget *parent = nullptr);

private:
    DrawingWidget *drawingWidget;
};

#endif
