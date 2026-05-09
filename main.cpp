#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickWindow>
#include "radio_worker.h"
#include <QThread>
#include <QQmlContext>


void myQmlMessageHandler(QtMsgType type, const QMessageLogContext &context, const QString &message)
{
    QByteArray localMsg = message.toLocal8Bit();
    switch (type) {
    case QtDebugMsg:
        fprintf(stderr, "QML Debug: %s\n", localMsg.constData());
        break;
    case QtInfoMsg:
        fprintf(stderr, "QML Info: %s\n", localMsg.constData());
        break;
    case QtWarningMsg:
        fprintf(stderr, "QML Warning: %s\n", localMsg.constData());
        break;
    case QtCriticalMsg:
        fprintf(stderr, "QML Critical: %s\n", localMsg.constData());
        break;
    case QtFatalMsg:
        fprintf(stderr, "QML Fatal: %s\n", localMsg.constData());
        abort();
    }
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    qInstallMessageHandler(myQmlMessageHandler);

    QQmlApplicationEngine engine;
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    qmlRegisterType<RadioWorker>("FmSdr", 1, 0, "Radio");
    engine.loadFromModule("fmsdr", "Main");

    return app.exec();
}
