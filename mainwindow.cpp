#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),ui(new Ui::MainWindow){
    ui->setupUi(this);
    projectmanager=new ProjectManager(ui->Filetree,this);
    editormanager=new EditorManager(ui->TabWidget,this);
    connect(ui->OpenFolder,&QAction::triggered,this,&MainWindow::openfolder);
    connect(projectmanager,&ProjectManager::openfile_req,editormanager,&EditorManager::openfile);
    connect(editormanager,&EditorManager::messagegenerated,ui->OutputText,&QPlainTextEdit::appendPlainText);
    connect(ui->Save,&QAction::triggered,editormanager,&EditorManager::savetab);
    connect(ui->Runprogram,&QAction::triggered,editormanager,&EditorManager::runtab);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::openfolder(){
    QString path=QFileDialog::getExistingDirectory(this,"Open Folder");
    if(path.isEmpty())return ;
    bool success=projectmanager->openproject(path);
    if(success)ui->OutputText->appendPlainText("Folder opened: "+path);
    else ui->OutputText->appendPlainText("Failed to open folder.");
}