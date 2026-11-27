
#include "mainwindow.h"
#include "drawingwidget.h"

#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QActionGroup>
#include <QToolBar>
#include <QPainter>
#include <QPixmap>
#include <QIcon>
#include <QColor>

// Створення іконки геометричної фігури
QIcon createShapeIcon(int shape)
{
    QPixmap pixmap(32, 32);
    pixmap.fill(Qt::transparent);

    QPainter painter(&pixmap);
    painter.setRenderHint(QPainter::Antialiasing);

    // Чорний контур фігур
    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(Qt::NoBrush);

    switch (shape)
    {
    case 0:
        // Іконка крапки
        painter.drawPoint(16, 16);
        painter.drawEllipse(14, 14, 4, 4);
        break;

    case 1:
        // Іконка лінії
        painter.drawLine(5, 27, 27, 5);
        break;

    case 2:
        // Іконка прямокутника без заливки
        painter.drawRect(5, 7, 22, 18);
        break;

    case 3:
        // Іконка еліпса з помаранчевою заливкою
        painter.setBrush(QColor(255, 165, 0));
        painter.drawEllipse(5, 9, 22, 14);
        break;
    }

    return QIcon(pixmap);
}

// Конструктор головного вікна
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), drawingWidget(new DrawingWidget(this))
{
    // Налаштування заголовка та розміру вікна
    setWindowTitle("Lab3 - Графічний редактор — Крапка");
    resize(900, 600);

    // Встановлення робочої області в центрі вікна
    setCentralWidget(drawingWidget);

    // Створення меню головного вікна
    QMenu *fileMenu = menuBar()->addMenu("Файл");
    QMenu *objectsMenu = menuBar()->addMenu("Об'єкти");
    QMenu *helpMenu = menuBar()->addMenu("Довідка");
    
    // Панель інструментів із відображенням лише іконок
QToolBar *toolBar = addToolBar("Інструменти");
toolBar->setMovable(false);
toolBar->setToolButtonStyle(Qt::ToolButtonIconOnly);

    // Група для вибору лише одного типу фігури
    QActionGroup *shapeGroup = new QActionGroup(this);
    shapeGroup->setExclusive(true);

    // Створення пункту меню для крапки
    QAction *pointAction = objectsMenu->addAction("Крапка");
    pointAction->setCheckable(true);
    shapeGroup->addAction(pointAction);
    connect(pointAction, &QAction::triggered, this, [this]()
{
    drawingWidget->setCurrentShape(0);
    setWindowTitle("Lab3 - Графічний редактор — Крапка");
});

    // Створення пункту меню для лінії
    QAction *lineAction = objectsMenu->addAction("Лінія");
    lineAction->setCheckable(true);
    shapeGroup->addAction(lineAction);
    connect(lineAction, &QAction::triggered, this, [this]()
{
    drawingWidget->setCurrentShape(1);
    setWindowTitle("Lab3 - Графічний редактор — Лінія");
});

    // Створення пункту меню для прямокутника
    QAction *rectangleAction = objectsMenu->addAction("Прямокутник");
    rectangleAction->setCheckable(true);
    shapeGroup->addAction(rectangleAction);
    connect(rectangleAction, &QAction::triggered, this, [this]()
{
    drawingWidget->setCurrentShape(2);
    setWindowTitle("Lab3 - Графічний редактор — Прямокутник");
});

    // Створення пункту меню для еліпса
    QAction *ellipseAction = objectsMenu->addAction("Еліпс");
    ellipseAction->setCheckable(true);
    shapeGroup->addAction(ellipseAction);
    connect(ellipseAction, &QAction::triggered, this, [this]()
{
    drawingWidget->setCurrentShape(3);
    setWindowTitle("Lab3 - Графічний редактор — Еліпс");
});

// Встановлення іконок для фігур
pointAction->setIcon(createShapeIcon(0));
lineAction->setIcon(createShapeIcon(1));
rectangleAction->setIcon(createShapeIcon(2));
ellipseAction->setIcon(createShapeIcon(3));

    // Додавання кнопок вибору фігур на панель інструментів
toolBar->addAction(pointAction);
toolBar->addAction(lineAction);
toolBar->addAction(rectangleAction);
toolBar->addAction(ellipseAction);

// Підказки для кнопок панелі інструментів
pointAction->setToolTip("Крапка");
lineAction->setToolTip("Лінія");
rectangleAction->setToolTip("Прямокутник");
ellipseAction->setToolTip("Еліпс");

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
