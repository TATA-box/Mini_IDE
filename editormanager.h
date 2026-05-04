#ifndef EDITORMANAGER_H
#define EDITORMANAGER_H

#include <QObject>
#include<QTabWidget>
#include <QFile>
#include <QFileInfo>
#include <QPlainTextEdit>
#include <QTextStream>
#include <QProcess>
#include <QDir>

class EditorManager : public QObject
{
    Q_OBJECT
public:
    explicit EditorManager(QTabWidget *_tab,QObject *parent = nullptr);
public slots:
    void openfile(const QString &filepath);
    void savetab();
    void runtab();
signals:
    void messagegenerated(const QString &message);
private slots:
    void closetab(int index);
private:
    QTabWidget *tab;
    int findopenedtab(const QString &filepath) const;
};

#endif // EDITORMANAGER_H
