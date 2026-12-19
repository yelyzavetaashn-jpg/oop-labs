
#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QPainter>
#include <QClipboard>
#include <QGuiApplication>
#include <QTextStream>
#include <QPoint>
#include <QVector>
#include <QLocalServer>
#include <QLocalSocket>
#include <algorithm>

class PlotWidget : public QWidget
{
public:
    explicit PlotWidget(QWidget *parent = nullptr)
        : QWidget(parent)
    {
        setMinimumSize(600, 450);
        readPointsFromClipboard();
    }

    // Повторне читання координат і оновлення графіка
    void updateGraph()
    {
        readPointsFromClipboard();
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.fillRect(rect(), Qt::white);

        if (points.isEmpty()) {
            painter.setPen(Qt::black);
            painter.drawText(rect(), Qt::AlignCenter,
                             "Немає даних для побудови графіка");
            return;
        }

        const int left = 60;
        const int right = width() - 30;
        const int top = 30;
        const int bottom = height() - 50;

        int minX = points.first().x();
        int maxX = points.last().x();
        int minY = points.first().y();
        int maxY = points.first().y();

        for (const QPoint &point : points) {
            minY = qMin(minY, point.y());
            maxY = qMax(maxY, point.y());
        }

        if (minX == maxX) {
            --minX;
            ++maxX;
        }

        if (minY == maxY) {
            --minY;
            ++maxY;
        }

        auto mapX = [&](int x) {
            return left + (x - minX) *
                   (right - left) / double(maxX - minX);
        };

        auto mapY = [&](int y) {
            return bottom - (y - minY) *
                   (bottom - top) / double(maxY - minY);
        };

        painter.setPen(QPen(Qt::black, 2));
        painter.drawLine(left, bottom, right, bottom);
        painter.drawLine(left, bottom, left, top);

        painter.drawText(right - 10, bottom + 30,
                         QString::number(maxX));
        painter.drawText(left - 35, bottom + 5,
                         QString::number(minX));
        painter.drawText(left - 40, top + 5,
                         QString::number(maxY));
        painter.drawText(left - 40, bottom,
                         QString::number(minY));

        painter.drawText(right - 15, bottom + 45, "X");
        painter.drawText(left - 35, top - 10, "Y");

        painter.setPen(QPen(Qt::blue, 2));

        for (int i = 1; i < points.size(); ++i) {
            painter.drawLine(
                QPointF(mapX(points[i - 1].x()),
                        mapY(points[i - 1].y())),
                QPointF(mapX(points[i].x()),
                        mapY(points[i].y()))
            );
        }

        painter.setBrush(Qt::red);

        for (const QPoint &point : points) {
            painter.drawEllipse(
                QPointF(mapX(point.x()), mapY(point.y())), 4, 4
            );
        }
    }

private:
    QVector<QPoint> points;

    void readPointsFromClipboard()
    {
        points.clear();

        QString data = QGuiApplication::clipboard()->text();
        QTextStream stream(&data);

        while (!stream.atEnd()) {
            QString line = stream.readLine();
            QStringList values = line.split(',');

            if (values.size() != 2)
                continue;

            bool okX, okY;
            int x = values[0].toInt(&okX);
            int y = values[1].toInt(&okY);

            if (okX && okY)
                points.append(QPoint(x, y));
        }

        std::sort(points.begin(), points.end(),
                  [](const QPoint &a, const QPoint &b) {
                      return a.x() < b.x();
                  });
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Перевіряємо, чи Object3 уже запущена
    QLocalSocket socket;
    socket.connectToServer("Object3Server");

    if (socket.waitForConnected(500)) {
        socket.write("REFRESH");
        socket.waitForBytesWritten(1000);
        socket.disconnectFromServer();

        return 0;
    }

    // Якщо Object3 ще не запущена — створюємо її
    QLocalServer::removeServer("Object3Server");

    QMainWindow window;
    window.setWindowTitle("Object3 — Графік");

    PlotWidget *plot = new PlotWidget();
    window.setCentralWidget(plot);

    QLocalServer server;

    if (!server.listen("Object3Server")) {
        return 1;
    }

    // Приймаємо команду оновлення графіка
    QObject::connect(&server, &QLocalServer::newConnection,
                     &window, [&]() {
        QLocalSocket *client = server.nextPendingConnection();

        QObject::connect(client, &QLocalSocket::readyRead,
                         &window, [&, client]() {
            QByteArray message = client->readAll();

            if (message.contains("REFRESH")) {
                plot->updateGraph();

                window.show();
                window.raise();
                window.activateWindow();
            }

            client->disconnectFromServer();
        });

        QObject::connect(client, &QLocalSocket::disconnected,
                         client, &QLocalSocket::deleteLater);
    });

    window.resize(700, 500);
    window.show();

    return app.exec();
}
