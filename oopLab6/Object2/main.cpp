
#include <QApplication>
#include <QMainWindow>
#include <QTableWidget>
#include <QHeaderView>
#include <QClipboard>
#include <QGuiApplication>
#include <QRandomGenerator>
#include <QVector>
#include <QPoint>
#include <QLocalServer>
#include <QLocalSocket>
#include <QMessageBox>

class Object2Window : public QMainWindow
{
public:
    Object2Window(QWidget *parent = nullptr)
        : QMainWindow(parent)
    {
        setWindowTitle("Object2 — Таблиця координат");
        resize(450, 400);

        table = new QTableWidget(this);
        table->setColumnCount(2);
        table->setHorizontalHeaderLabels({"X", "Y"});
        table->horizontalHeader()->setStretchLastSection(true);

        setCentralWidget(table);

        server = new QLocalServer(this);

        if (!server->listen("Object2Server")) {
            QMessageBox::critical(this, "Помилка",
                                  "Не вдалося запустити сервер Object2.");
        }

        connect(server, &QLocalServer::newConnection,
                this, [this]() {
            QLocalSocket *socket = server->nextPendingConnection();

            connect(socket, &QLocalSocket::readyRead,
                    this, [this, socket]() {
                QString message = QString::fromUtf8(socket->readAll());
                QStringList values = message.trimmed().split(' ');

                if (values.size() == 6 && values[0] == "GENERATE") {
                    bool ok[5];

                    int n = values[1].toInt(&ok[0]);
                    int xmin = values[2].toInt(&ok[1]);
                    int xmax = values[3].toInt(&ok[2]);
                    int ymin = values[4].toInt(&ok[3]);
                    int ymax = values[5].toInt(&ok[4]);

                    bool valid = true;
                    for (bool result : ok)
                        valid = valid && result;

                    if (valid && n > 0 &&
                        xmin <= xmax && ymin <= ymax) {
                        generatePoints(n, xmin, xmax, ymin, ymax);
                    }
                }

                socket->disconnectFromServer();
            });

            connect(socket, &QLocalSocket::disconnected,
                    socket, &QLocalSocket::deleteLater);
        });
    }

    void generatePoints(int nPoint, int xMin, int xMax,
                        int yMin, int yMax)
    {
        points.clear();
        table->clearContents();
        table->setRowCount(nPoint);

        QString clipboardData;

        for (int i = 0; i < nPoint; ++i) {
            int x = QRandomGenerator::global()->bounded(xMin, xMax + 1);
            int y = QRandomGenerator::global()->bounded(yMin, yMax + 1);

            points.append(QPoint(x, y));

            table->setItem(i, 0,
                           new QTableWidgetItem(QString::number(x)));
            table->setItem(i, 1,
                           new QTableWidgetItem(QString::number(y)));

            clipboardData += QString("%1,%2\n").arg(x).arg(y);
        }

        QGuiApplication::clipboard()->setText(clipboardData);

        // Повідомляємо Lab6 про готовність координат
        QLocalSocket socket;
        socket.connectToServer("Lab6Server");

        if (socket.waitForConnected(1000)) {
            socket.write("DATA_READY");
            socket.waitForBytesWritten(1000);
            socket.disconnectFromServer();
        }

        show();
        raise();
        activateWindow();
    }

private:
    QTableWidget *table;
    QVector<QPoint> points;
    QLocalServer *server;
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    if (argc != 6)
        return 1;

    int nPoint = QString(argv[1]).toInt();
    int xMin = QString(argv[2]).toInt();
    int xMax = QString(argv[3]).toInt();
    int yMin = QString(argv[4]).toInt();
    int yMax = QString(argv[5]).toInt();

    if (nPoint <= 0 || xMin > xMax || yMin > yMax)
        return 1;

    // Перевіряємо, чи Object2 уже працює
    QLocalSocket socket;
    socket.connectToServer("Object2Server");

    if (socket.waitForConnected(500)) {
        QString message = QString("GENERATE %1 %2 %3 %4 %5")
                              .arg(nPoint)
                              .arg(xMin)
                              .arg(xMax)
                              .arg(yMin)
                              .arg(yMax);

        socket.write(message.toUtf8());
        socket.waitForBytesWritten(1000);
        socket.disconnectFromServer();

        return 0;
    }

    // Якщо програми ще немає — створюємо її
    QLocalServer::removeServer("Object2Server");

    Object2Window window;
    window.generatePoints(nPoint, xMin, xMax, yMin, yMax);
    window.show();

    return app.exec();
}
