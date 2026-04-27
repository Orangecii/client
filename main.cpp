#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "ClientSocket.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    ClientSocket client;
    engine.rootContext()->setContextProperty("client", &client);

    engine.loadFromModule("client", "Main");

    return app.exec();
}