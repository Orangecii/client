#include "FileWorker.h"
#include <QFile>
#include <QDir>
#include <QThread>
#include <QDebug>

FileWorker::FileWorker(QObject *parent) : QObject(parent) {}

void FileWorker::saveFile(QByteArray data)
{
    QString path = QDir::currentPath() + "/download.csv";

    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(data);
        file.close();
    }

    // Test lag
    QThread::sleep(3);

    qDebug() << "File saved at:" << path;

    emit finished();
}