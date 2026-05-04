#ifndef PROJECTMANAGER_H
#define PROJECTMANAGER_H

#include <QObject>
#include <QFileSystemModel>
#include <QTreeView>
#include <QString>
#include <QDir>

class ProjectManager : public QObject
{
    Q_OBJECT
public:
    explicit ProjectManager(QTreeView *_filetree,QObject *parent = nullptr);
    bool openproject(const QString &folderpath);
private slots:
    void openfile(const QModelIndex &index);
private:
    QTreeView *filetree;
    QFileSystemModel *filemodel;
    QString projectpath;
signals:
    void openfile_req(const QString &filepath);
};

#endif // PROJECTMANAGER_H
