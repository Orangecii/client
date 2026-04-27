#include "ClientSocket.h"
#include "FileWorker.h"

#include <QDebug>
#include <QFile>
#include <QDir>
#include <QTimer>
#include <QThread>
#include <QJsonDocument>
#include <QJsonObject>

// =========================
// CONSTRUCTOR
// =========================
ClientSocket::ClientSocket(QObject *parent) : QObject(parent)
{
    // =========================
    // THREAD + WORKER
    // =========================
    fileThread = new QThread(this);
    worker = new FileWorker();

    worker->moveToThread(fileThread);

    // gửi data sang worker (async)
    connect(this, &ClientSocket::saveFileSignal,
            worker, &FileWorker::saveFile,
            Qt::QueuedConnection);

    // khi worker xong
    connect(worker, &FileWorker::finished, this, [&]() {
        emit logMessage("Download complete → saved download.csv");
    });

    // cleanup worker khi thread kết thúc
    connect(fileThread, &QThread::finished,
            worker, &QObject::deleteLater);

    // KHÔNG quit thread nữa ❗
    fileThread->start();

    // =========================
    // CONNECTED
    // =========================
    connect(&socket, &QTcpSocket::connected, this, [&]() {

        emit logMessage("Connected to server");

        // auto SUBSCRIBE
        QJsonObject obj;
        obj["type"] = "command";
        obj["action"] = "SUBSCRIBE";

        socket.write(QJsonDocument(obj).toJson(QJsonDocument::Compact) + "\n");
    });

    // =========================
    // DISCONNECTED + RECONNECT
    // =========================
    connect(&socket, &QTcpSocket::disconnected, this, [&]() {

        emit logMessage("Disconnected → reconnecting...");
        QTimer::singleShot(2000, this, &ClientSocket::connectToServer);
    });

    // =========================
    // ❗ FIX: HANDLE CONNECT FAIL
    // =========================
    connect(&socket, &QTcpSocket::errorOccurred, this,
            [&](QAbstractSocket::SocketError error) {

                Q_UNUSED(error);

                emit logMessage("❌ Connection failed: " + socket.errorString());

                // retry sau 2s
                QTimer::singleShot(2000, this, &ClientSocket::connectToServer);
            });

    // =========================
    // ❗ FIX: STATE CHANGE (debug + UX)
    // =========================
    connect(&socket, &QTcpSocket::stateChanged, this,
            [&](QAbstractSocket::SocketState state) {

                if (state == QAbstractSocket::ConnectingState) {
                    emit logMessage("Connecting...");
                }

                if (state == QAbstractSocket::UnconnectedState) {
                    emit logMessage("Disconnected");
                }
            });

    // =========================
    // RECEIVE DATA (JSON)
    // =========================
    connect(&socket, &QTcpSocket::readyRead, this, [&]() {

        QByteArray data = socket.readAll();
        buffer += data;

        while (buffer.contains('\n')) {

            int index = buffer.indexOf('\n');
            QByteArray line = buffer.left(index).trimmed();
            buffer.remove(0, index + 1);

            QJsonDocument doc = QJsonDocument::fromJson(line);
            if (!doc.isObject()) continue;

            QJsonObject obj = doc.object();
            QString type = obj["type"].toString();

            // =========================
            // TELEMETRY
            // =========================
            if (type == "telemetry") {

                QString text = QString("%1,%2,%3")
                .arg(obj["timestamp"].toString())
                    .arg(obj["temp"].toInt())
                    .arg(obj["cpu"].toInt());

                emit telemetryReceived(text);
            }

            // =========================
            // FILE START
            // =========================
            else if (type == "file_start") {

                totalSize = obj["size"].toInt();
                receivedSize = 0;
                fileBuffer.clear();

                emit logMessage("Start receiving file...");
            }

            // =========================
            // FILE CHUNK
            // =========================
            else if (type == "file_chunk") {

                QByteArray chunk = QByteArray::fromBase64(
                    obj["data"].toString().toUtf8()
                    );

                fileBuffer += chunk;
                receivedSize += chunk.size();

                if (totalSize > 0) {
                    int percent = (receivedSize * 100) / totalSize;
                    emit progressChanged(percent);
                }
            }

            // =========================
            // FILE END
            // =========================
            else if (type == "file_end") {

                emit logMessage("Saving file in background...");

                emit saveFileSignal(fileBuffer);

                totalSize = 0;
                receivedSize = 0;
                fileBuffer.clear();
            }
        }
    });
}

// =========================
// DESTRUCTOR
// =========================
ClientSocket::~ClientSocket()
{
    fileThread->quit();
    fileThread->wait();
}

// =========================
// CONNECT
// =========================
void ClientSocket::connectToServer()
{
    if (socket.state() == QAbstractSocket::ConnectedState) {
        emit logMessage("Already connected");
        return;
    }

    socket.abort(); // 🔥 FIX: reset socket trước khi connect

    emit logMessage("Connecting...");
    socket.connectToHost("127.0.0.1", 1234);
}

// =========================
// REQUEST LOG
// =========================
void ClientSocket::requestLog()
{
    if (socket.state() == QAbstractSocket::ConnectedState) {

        QJsonObject obj;
        obj["type"] = "command";
        obj["action"] = "REQUEST_LOG";

        QByteArray json =
            QJsonDocument(obj).toJson(QJsonDocument::Compact) + "\n";

        socket.write(json);

        emit logMessage("REQUEST_LOG sent");
    } else {
        emit logMessage("Not connected");
    }
}