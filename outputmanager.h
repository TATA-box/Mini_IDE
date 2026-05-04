#ifndef OUTPUTMANAGER_H
#define OUTPUTMANAGER_H

#include <QObject>

class OutputManager : public QObject
{
    Q_OBJECT
public:
    explicit OutputManager(QObject *parent = nullptr);

signals:
};

#endif // OUTPUTMANAGER_H
