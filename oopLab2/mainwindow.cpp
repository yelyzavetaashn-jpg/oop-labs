
#include "mainwindow.h"
#include "drawingwidget.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>

// Конструктор головного вікна
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), drawingWidget(new DrawingWidget(this))
{
    // Налаштування заголовка та розміру вікна
    setWindowTitle("Lab2 - Графічний редактор");
    resize(900, 600);

    // Встановлення робочої області в центрі вікна
    setCentralWidget(drawingWidget);

    // Створення меню головного вікна
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    QMenu *objectsMenu = menuBar()->addMenu("Об'єкти");
    QMenu *helpMenu = menuBar()->addMenu("Довідка");

    // Група для вибору лише одного типу фігури
    QActionGroup *shapeGroup = new QActionGroup(this);
    shapeGroup->setExclusive(true);

    // Створення пункту меню для крапки
    QAction *pointAction = objectsMenu->addAction("Крапка");
    pointAction->setCheckable(true);
    shapeGroup->addAction(pointAction);

    // Створення пункту меню для лінії
    QAction *lineAction = objectsMenu->addAction("Лінія");
    lineAction->setCheckable(true);
    shapeGroup->addAction(lineAction);

    // Створення пункту меню для прямокутника
    QAction *rectangleAction = objectsMenu->addAction("Прямокутник");
    rectangleAction->setCheckable(true);
    shapeGroup->addAction(rectangleAction);

    // Створення пункту меню для еліпса
    QAction *ellipseAction = objectsMenu->addAction("Еліпс");
    ellipseAction->setCheckable(true);
    shapeGroup->addAction(ellipseAction);

    // Початково вибрана крапка
    pointAction->setChecked(true);
    drawingWidget->setCurrentShape(0);

    // Реакція на вибір крапки
    connect(pointAction, &QAction::triggered, this, [this]()
    {
        drawingWidget->setCurrentShape(0);
    });

    // Реакція на вибір лінії
    connect(lineAction, &QAction::triggered, this, [this]()
    {
        drawingWidget->setCurrentShape(1);
    });

    // Реакція на вибір прямокутника
    connect(rectangleAction, &QAction::triggered, this, [this]()
    {
        drawingWidget->setCurrentShape(2);
    });

    // Реакція на вибір еліпса
    connect(ellipseAction, &QAction::triggered, this, [this]()
    {
        drawingWidget->setCurrentShape(3);
    });
}
