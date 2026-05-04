#include "editormanager.h"

EditorManager::EditorManager(QTabWidget *_tab,QObject *parent)
    : QObject(parent),tab(_tab){
    tab->clear();
    tab->setTabsClosable(true);
    connect(tab, &QTabWidget::tabCloseRequested,this, &EditorManager::closetab);
}

void EditorManager::openfile(const QString &filepath){
    int openindex=findopenedtab(filepath);
    if(openindex!=-1){
        tab->setCurrentIndex(openindex);
        return ;
    }
    QFile file(filepath);
    if(!file.open(QIODevice::ReadOnly |QIODevice::Text))emit messagegenerated("Failed to open file: " + filepath);
    QTextStream fin(&file);
    QPlainTextEdit *editor=new QPlainTextEdit(tab);
    editor->setPlainText(fin.readAll());
    editor->document()->setModified(false);
    file.close();
    editor->setProperty("filepath",filepath);
    QFileInfo fileinfo(filepath);
    QString filename=fileinfo.fileName();
    int index=tab->addTab(editor,filename);
    tab->setCurrentIndex(index);
    return ;
}

void EditorManager::savetab(){
    for(int i=0;i<tab->count();i++){
        QPlainTextEdit *editor = qobject_cast<QPlainTextEdit *>(tab->widget(i));
        if(editor==nullptr||!editor->document()->isModified())continue;
        QString filepath=editor->property("filepath").toString();
        QFile file(filepath);
        if(!file.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)){
            emit messagegenerated("Failed to save file: "+filepath);
            continue;
        }
        QTextStream fout(&file);
        fout<<editor->toPlainText();
        file.close();
        editor->document()->setModified(false);
        emit messagegenerated("File saved: "+filepath);
    }
}

void EditorManager::runtab(){
    QPlainTextEdit *editor=qobject_cast<QPlainTextEdit *>(tab->currentWidget());
    QFileInfo fileinfo(editor->property("filepath").toString());

    QString sourcePath = fileinfo.absoluteFilePath();
    QString outputPath = fileinfo.absolutePath() + "/" + fileinfo.baseName();
    #ifdef Q_OS_WIN
        outputPath += ".exe";
    #endif
    emit messagegenerated("Compiling: "+sourcePath);
    QProcess compileProcess;
    QStringList compileArgs;
    compileArgs << sourcePath << "-o" << outputPath;
    compileProcess.start("g++", compileArgs);
    if(!compileProcess.waitForStarted()){
        emit messagegenerated("Failed to start compiler. Please check whether g++ is installed and added to PATH.");
        return;
    }
    compileProcess.waitForFinished();
    QString compileOutput=compileProcess.readAllStandardOutput();
    QString compileError=compileProcess.readAllStandardError();
    if(!compileOutput.isEmpty())emit messagegenerated(compileOutput);
    if(!compileError.isEmpty())emit messagegenerated(compileError);
    if(compileProcess.exitCode()!=0){
        emit messagegenerated("Compile failed.");
        return;
    }
    emit messagegenerated("Compile succeeded.");
    emit messagegenerated("Running program:");

    QProcess runProcess;
    runProcess.setWorkingDirectory(fileinfo.absolutePath());
    runProcess.start(outputPath);
    if(!runProcess.waitForStarted()){
        emit messagegenerated("Failed to start program.");
        return;
    }
    runProcess.waitForFinished();
    QString runOutput=runProcess.readAllStandardOutput();
    QString runError=runProcess.readAllStandardError();
    if(!runOutput.isEmpty())emit messagegenerated(runOutput);
    if(!runError.isEmpty())emit messagegenerated(runError);
    emit messagegenerated("Program finished.");
}

int EditorManager::findopenedtab(const QString &filepath)const
{
    for(int i=0;i<tab->count();i++){
        QWidget *widget=tab->widget(i);
        if(widget==nullptr)continue;
        if(widget->property("filepath").toString()==filepath)return i;
    }
    return -1;
}

void EditorManager::closetab(int index)
{
    QWidget *widget=tab->widget(index);
    tab->removeTab(index);
    if(widget!=nullptr)widget->deleteLater();
}