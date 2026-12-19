
#include <QApplication>
#include <QMainWindow>
#include <QMenuBar>
#include <QAction>
#include <QDialog>
#include <QFormLayout>
#include <QSpinBox>
#include <QPushButton>
#include <QMessageBox>
#include <QProcess>
#include <QLocalServer>
#include <QLocalSocket>
#include <QDir>
#include <QFileInfo>
#include <QCoreApplication>

class Lab6Window : public QMainWindow
{
public:
    Lab6Window(QWidget *parent = nullptr)
        : QMainWindow(parent)
    {
        setWindowTitle("Lab6 — Менеджер програм");
        resize(600, 400);

        server = new QLocalServer(this);
        QLocalServer::removeServer("Lab6Server");

        if (!server->listen("Lab6Server")) {
            QMessageBox::critical(this, "Помилка",
                                  "Не вдалося створити сервер.");
        }

        connect(server, &QLocalServer::newConnection,
                this, [this]() {
            QLocalSocket *socket = server->nextPendingConnection();

            connect(socket, &QLocalSocket::readyRead,
                    this, [this, socket]() {
                QByteArray message = socket->readAll();

                if (message.contains("DATA_READY")) {
                    socket->disconnectFromServer();
                    startObject3();
                }
            });

            connect(socket, &QLocalSocket::disconnected,
                    socket, &QLocalSocket::deleteLater);
        });

        QMenu *menu = menuBar()->addMenu("Робота");
        QAction *startAction = menu->addAction("Почати роботу");

        connect(startAction, &QAction::triggered,
                this, [this]() {
            showParameterDialog();
        });
    }

    ~Lab6Window()
    {
        stopProcess(object2Process);
        stopProcess(object3Process);
    }

private:
    QLocalServer *server;
    QProcess *object2Process = nullptr;
    QProcess *object3Process = nullptr;

    // Завершення попереднього процесу
    void stopProcess(QProcess *process)
    {
        if (process &&
            process->state() != QProcess::NotRunning) {

            process->terminate();

            if (!process->waitForFinished(2000)) {
                process->kill();
                process->waitForFinished(2000);
            }
        }
    }

    void showParameterDialog()
    {
        QDialog dialog(this);
        dialog.setWindowTitle("Параметри");

        QFormLayout layout(&dialog);

        QSpinBox nPoint;
        QSpinBox xMin;
        QSpinBox xMax;
        QSpinBox yMin;
        QSpinBox yMax;

        nPoint.setRange(1, 1000);
        nPoint.setValue(10);

        xMin.setRange(-100000, 100000);
        xMin.setValue(0);

        xMax.setRange(-100000, 100000);
        xMax.setValue(100);

        yMin.setRange(-100000, 100000);
        yMin.setValue(0);

        yMax.setRange(-100000, 100000);
        yMax.setValue(100);

        layout.addRow("Кількість точок:", &nPoint);
        layout.addRow("X мінімум:", &xMin);
        layout.addRow("X максимум:", &xMax);
        layout.addRow("Y мінімум:", &yMin);
        layout.addRow("Y максимум:", &yMax);

        QPushButton executeButton("Виконати");
        layout.addRow(&executeButton);

        connect(&executeButton, &QPushButton::clicked,
                &dialog, &QDialog::accept);

        if (dialog.exec() == QDialog::Accepted) {
            if (xMin.value() > xMax.value() ||
                yMin.value() > yMax.value()) {
                QMessageBox::warning(this, "Помилка",
                                     "Мінімальне значення не може "
                                     "бути більшим за максимальне.");
                return;
            }

            startObject2(nPoint.value(),
                         xMin.value(), xMax.value(),
                         yMin.value(), yMax.value());
        }
    }

    void startObject2(int n, int xmin, int xmax,
                      int ymin, int ymax)
    {
        // Закриваємо попередні вікна
        stopProcess(object2Process);
        stopProcess(object3Process);

        QString program = QDir::cleanPath(
            QCoreApplication::applicationDirPath() + "/Object2"
        );

        if (!QFileInfo::exists(program)) {
            QMessageBox::critical(this, "Помилка",
                                  "Не знайдено програму Object2.");
            return;
        }

        if (!object2Process)
            object2Process = new QProcess(this);

        QStringList arguments = {
            QString::number(n),
            QString::number(xmin),
            QString::number(xmax),
            QString::number(ymin),
            QString::number(ymax)
        };

        object2Process->start(program, arguments);

        if (!object2Process->waitForStarted(3000)) {
            QMessageBox::critical(this, "Помилка",
                                  "Не вдалося запустити Object2.");
        }
    }

    void startObject3()
    {
        QString program = QDir::cleanPath(
            QCoreApplication::applicationDirPath() + "/Object3"
        );

        if (!QFileInfo::exists(program)) {
            QMessageBox::critical(this, "Помилка",
                                  "Не знайдено програму Object3.");
            return;
        }

        if (object3Process &&
            object3Process->state() != QProcess::NotRunning) {
            return;
        }

        if (!object3Process)
            object3Process = new QProcess(this);

        object3Process->start(program);
    }
};

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Lab6Window window;
    window.show();

    return app.exec();
}
