#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QFileDialog>
#include "projectmanager.h"
#include "editormanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private slots:
    void openfolder();
private:
    Ui::MainWindow *ui;
    ProjectManager *projectmanager;
    EditorManager *editormanager;
};
#endif // MAINWINDOW_H
