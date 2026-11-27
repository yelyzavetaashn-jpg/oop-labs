
#include "drawingwidget.h"

#include "point.h"
#include "line.h"
#include "rectangle.h"
#include "ellipse.h"

#include <QPainter>
#include <QMouseEvent>

// Конструктор робочої області
DrawingWidget::DrawingWidget(QWidget *parent)
    : QWidget(parent), shapeCount(0), currentShape(0), drawing(false)
{
    // Початкове очищення масиву вказівників
    for (int i = 0; i < 129; i++)
    {
        pcshape[i] = nullptr;
    }

    // Встановлення білого фону полотна
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);

    // Встановлення мінімального розміру полотна
    setMinimumSize(600, 400);
}

// Деструктор: видалення всіх створених фігур
DrawingWidget::~DrawingWidget()
{
    for (int i = 0; i < shapeCount; i++)
    {
        delete pcshape[i];
    }
}

// Вибір типу фігури
void DrawingWidget::setCurrentShape(int shapeType)
{
    currentShape = shapeType;
}

// Малювання збережених фігур та гумового сліду

// Малювання фігур та гумового сліду
void DrawingWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);

    // Малювання всіх збережених фігур
    for (int i = 0; i < shapeCount; i++)
    {
        pcshape[i]->draw(painter);
    }

    // Попередній перегляд фігури під час руху миші
    if (drawing)
    {
        // Червоний суцільний гумовий слід
        painter.setPen(QPen(Qt::red, 1, Qt::SolidLine));
        painter.setBrush(Qt::NoBrush);

        switch (currentShape)
        {
        case 0:
            painter.drawPoint(startPoint);
            break;

        case 1:
            painter.drawLine(startPoint, endPoint);
            break;

        case 2:
        {
            // Прямокутник від центра до кута
            int dx = endPoint.x() - startPoint.x();
            int dy = endPoint.y() - startPoint.y();

            QRect rect(
                startPoint.x() - qAbs(dx),
                startPoint.y() - qAbs(dy),
                2 * qAbs(dx),
                2 * qAbs(dy)
            );

            painter.drawRect(rect);
            break;
        }

        case 3:
        {
            // Еліпс за двома протилежними кутами
            QRect rect(startPoint, endPoint);
            painter.drawEllipse(rect.normalized());
            break;
        }
        }
    }
}

    


// Обробка натискання лівої кнопки миші
void DrawingWidget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && shapeCount < 129)
    {
        startPoint = event->pos();
        endPoint = startPoint;
        drawing = true;
        update();
    }
}

// Обробка руху миші під час малювання
void DrawingWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (drawing)
    {
        endPoint = event->pos();
        update();
    }
}

// Обробка відпускання лівої кнопки миші
void DrawingWidget::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && drawing)
    {
        endPoint = event->pos();

        // Створення вибраної геометричної фігури
        switch (currentShape)
        {
        case 0:
            pcshape[shapeCount++] = new Point(startPoint, endPoint);
            break;

        case 1:
            pcshape[shapeCount++] = new Line(startPoint, endPoint);
            break;

        case 2:
            pcshape[shapeCount++] = new Rectangle(startPoint, endPoint);
            break;

        case 3:
            pcshape[shapeCount++] = new Ellipse(startPoint, endPoint);
            break;
        }

        drawing = false;

        // Оновлення робочої області
        update();
    }
}
