
#include "drawingwidget.h"

#include "point.h"
#include "line.h"
#include "rectangle.h"
#include "ellipse.h"
#include "linewithcircles.h"
#include "cube.h"
#include "shapefactory.h"

#include <QPainter>
#include <QMouseEvent>
#include <QFile>
#include <QTextStream>

// Конструктор робочої області
DrawingWidget::DrawingWidget(QWidget *parent)
    : QWidget(parent), shapeCount(0), selectedIndex(-1),
  currentShape(0), drawing(false)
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

// Встановлення callback для повідомлення про зміну фігур
void DrawingWidget::setOnShapesChanged(std::function<void()> callback)
{
    onShapesChanged = callback;
}

// Збереження всіх фігур у файл
bool DrawingWidget::saveToFile(const QString &fileName) const
{
    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return false;

    QTextStream out(&file);

    for (int i = 0; i < shapeCount; i++)
    {
        QPoint start = pcshape[i]->getStartPoint();
        QPoint end = pcshape[i]->getEndPoint();

        out << pcshape[i]->typeName() << ";"
            << start.x() << ";"
            << start.y() << ";"
            << end.x() << ";"
            << end.y() << "\n";
    }

    file.close();
    return true;
}

// Завантаження фігур із файлу
bool DrawingWidget::loadFromFile(const QString &fileName)
{
    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);

    // Видалення попередніх фігур
    for (int i = 0; i < shapeCount; i++)
    {
        delete pcshape[i];
        pcshape[i] = nullptr;
    }

    shapeCount = 0;
    selectedIndex = -1;

    while (!in.atEnd() && shapeCount < 129)
    {
        QString line = in.readLine();
        QStringList data = line.split(';');

        if (data.size() != 5)
            continue;

        QString type = data[0];
        QPoint start(data[1].toInt(), data[2].toInt());
        QPoint end(data[3].toInt(), data[4].toInt());

        // Створення фігури через фабрику за її назвою
Shape *shape = ShapeFactory::create(type, start, end);

        if (shape)
            pcshape[shapeCount++] = shape;
    }

    file.close();
    update();

    if (onShapesChanged)
        onShapesChanged();

    return true;
}

// Отримання інформації про всі фігури для таблиці
QStringList DrawingWidget::getShapesInfo() const
{
    QStringList info;

    for (int i = 0; i < shapeCount; i++)
    {
        QPoint start = pcshape[i]->getStartPoint();
        QPoint end = pcshape[i]->getEndPoint();

        info << QString("%1;%2;%3;%4;%5")
                    .arg(pcshape[i]->typeName())
                    .arg(start.x())
                    .arg(start.y())
                    .arg(end.x())
                    .arg(end.y());
    }

    return info;
}

// Виділення фігури за індексом
void DrawingWidget::selectShape(int index)
{
    if (index >= 0 && index < shapeCount)
        selectedIndex = index;
    else
        selectedIndex = -1;

    update();

    if (onShapesChanged)
    onShapesChanged();
}

// Видалення фігури за індексом
void DrawingWidget::deleteShape(int index)
{
    if (index < 0 || index >= shapeCount)
        return;

    delete pcshape[index];

    for (int i = index; i < shapeCount - 1; i++)
    {
        pcshape[i] = pcshape[i + 1];
    }

    pcshape[shapeCount - 1] = nullptr;
    shapeCount--;

    selectedIndex = -1;
    update();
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

    // Підсвічування вибраної фігури
    if (i == selectedIndex)
    {
        painter.save();
        painter.setPen(QPen(Qt::red, 3, Qt::DashLine));
        painter.setBrush(Qt::NoBrush);

        QPoint start = pcshape[i]->getStartPoint();
        QPoint end = pcshape[i]->getEndPoint();

        QRect highlightRect(start, end);
        painter.drawRect(highlightRect.normalized());

        painter.restore();
    }
}


    // Попередній перегляд фігури під час руху миші
    if (drawing)
    {
        // Червоний суцільний гумовий слід
        painter.setPen(QPen(Qt::red, 1, Qt::DashLine));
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
        case 4:
        {
            // Попередній перегляд лінії з кружечками
            painter.drawLine(startPoint, endPoint);
            painter.drawEllipse(startPoint.x() - 5, startPoint.y() - 5, 10, 10);
            painter.drawEllipse(endPoint.x() - 5, endPoint.y() - 5, 10, 10);
            break;
        }

        case 5:
        {
            // Попередній перегляд каркасного куба
            int dx = endPoint.x() - startPoint.x();
            int dy = endPoint.y() - startPoint.y();
            int offset = qMin(qAbs(dx), qAbs(dy)) / 3;

            QRect frontRect(startPoint, endPoint);
            QRect backRect(
                startPoint.x() + offset,
                startPoint.y() - offset,
                endPoint.x() - startPoint.x(),
                endPoint.y() - startPoint.y()
            );

            painter.drawRect(frontRect.normalized());
            painter.drawRect(backRect.normalized());

            painter.drawLine(frontRect.topLeft(), backRect.topLeft());
            painter.drawLine(frontRect.topRight(), backRect.topRight());
            painter.drawLine(frontRect.bottomLeft(), backRect.bottomLeft());
            painter.drawLine(frontRect.bottomRight(), backRect.bottomRight());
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

        // Створення фігури через фабрику
if (shapeCount < 129)
{
    Shape *newShape = ShapeFactory::create(
        currentShape, startPoint, endPoint
    );

    if (newShape)
        pcshape[shapeCount++] = newShape;
}

        drawing = false;

        // Оновлення робочої області
        update();

        // Повідомлення про додавання нової фігури
if (onShapesChanged)
    onShapesChanged();
    }
}
