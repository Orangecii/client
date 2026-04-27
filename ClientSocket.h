#pragma once
#include <QObject>
#include <QTcpSocket>
#include <QTimer>
#include <QThread>
#include "FileWorker.h"

class ClientSocket : public QObject {
    Q_OBJECT

public:
    explicit ClientSocket(QObject *parent = nullptr);\
    ~ClientSocket();

    Q_INVOKABLE void connectToServer();
    Q_INVOKABLE void requestLog();

signals:
    void telemetryReceived(QString data);
    void logMessage(QString msg);
    void progressChanged(int percent);
    void saveFileSignal(QByteArray data);

private:
    QTcpSocket socket;
    QByteArray buffer;
    QByteArray fileBuffer;
    qint64 totalSize = 0;
    qint64 receivedSize = 0;
    QThread *fileThread;
    FileWorker *worker;
};