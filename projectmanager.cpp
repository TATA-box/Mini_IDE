#include "projectmanager.h"

ProjectManager::ProjectManager(QTreeView *_filetree,QObject *parent)
    : QObject(parent),filetree(_filetree),filemodel(new QFileSystemModel(this)){
    filetree->setModel(filemodel);
    connect(filetree,&QTreeView::doubleClicked,this,&ProjectManager::openfile);
}

bool ProjectManager::openproject(const QString &folderpath){
    QDir dir(folderpath);
    if(!dir.exists())return false;
    projectpath=folderpath;
    QModelIndex root_index=filemodel->setRootPath(folderpath);
    filetree->setRootIndex(root_index);
    filetree->hideColumn(1);
    filetree->hideColumn(2);
    filetree->hideColumn(3);
    return true;
}

void ProjectManager::openfile(const QModelIndex &index){
    if(!index.isValid()||filemodel->isDir(index))return;
    emit openfile_req(filemodel->filePath(index));
}