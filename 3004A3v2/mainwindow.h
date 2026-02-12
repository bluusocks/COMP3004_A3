#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "controlsystem.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    ControlSystem csys;

private slots: //These trigger when buttons are pressed
    void populate();
    void goUp();
    void goDown();
    void goDest();
    void toggleOverload();
    void fire();
    void powerOut();
    void help();
    void doorBlock();
    void stepTime();
};
#endif // MAINWINDOW_H
