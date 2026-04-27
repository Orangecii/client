#ifndef FILEWORKER_H
#define FILEWORKER_H

#include <QObject>
#include <QByteArray>

class FileWorker : public QObject
{
    Q_OBJECT
public:
    explicit FileWorker(QObject *parent = nullptr);

public slots:
    void saveFile(QByteArray data);

signals:
    void finished();
};

#endif