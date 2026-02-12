#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    //Button connections, they all connect to a local function that redirects them to a function in the controlsystem
        //(except populate, which creates the controlsystem)
    connect(ui->startButton, SIGNAL(released()), this, SLOT(populate()));
    connect(ui->upButton, SIGNAL(released()), this, SLOT(goUp()));
    connect(ui->downButton, SIGNAL(released()), this, SLOT(goDown()));
    connect(ui->destButton, SIGNAL(released()), this, SLOT(goDest()));
    connect(ui->overloadButton, SIGNAL(released()), this, SLOT(toggleOverload()));
    connect(ui->fireButton, SIGNAL(released()), this, SLOT(fire()));
    connect(ui->powerButton, SIGNAL(released()), this, SLOT(powerOut()));
    connect(ui->stepButton, SIGNAL(released()), this, SLOT(stepTime()));
    connect(ui->helpButton, SIGNAL(released()), this, SLOT(help()));
    connect(ui->doorButton, SIGNAL(released()), this, SLOT(doorBlock()));
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::populate()
{
    ui->consoleOut->append("Simulation started.\n");

    //clear any previous inputs
    ui->elevSelect->clear();
    ui->destFloorSelect->clear();
    ui->pickupFloorSelect->clear();
    ui->allocSelect->clear();

    //create control System
    csys = ControlSystem(ui->numElevatorEntry->toPlainText().toInt(), ui->numFloorEntry->toPlainText().toInt());

    //Populate elevator inputs
    for(int i=0; i<csys.getNumElevators();i++){
        ui->elevSelect->addItem(QString::number(i));
    }
    //populate floor inputs
    for(int i=0; i<csys.getNumFloors();i++){
        ui->destFloorSelect->addItem(QString::number(i));
        ui->pickupFloorSelect->addItem(QString::number(i));
    }

    //populate the allocation strategy combo box
    for(int i=0; i<2; i++){
        ui->allocSelect->addItem(QString::number(i));
    }
}

void MainWindow::goUp()
{
    //sends currently selected pickupfloor and allocation strategy to the csys
    string s = csys.goUp(ui->pickupFloorSelect->currentText().toInt(), ui->allocSelect->currentText().toInt());
    ui->consoleOut->append(QString::fromStdString(s));
}

void MainWindow::goDown()
{
    //sends currently selected pickupfloor and allocation strategy to the csys
    string s = csys.goDown(ui->pickupFloorSelect->currentText().toInt(), ui->allocSelect->currentText().toInt());
    ui->consoleOut->append(QString::fromStdString(s));
}

void MainWindow::goDest()
{
    //sends currently selected elevator, destination, and allocation strategy to the csys
    string s = csys.goDest(ui->elevSelect->currentText().toInt(), ui->destFloorSelect->currentText().toInt(), ui->allocSelect->currentText().toInt());
    ui->consoleOut->append(QString::fromStdString(s));
}

void MainWindow::toggleOverload()
{
    //overloads the selected elevator
    csys.toggleOverload(ui->elevSelect->currentText().toInt());
}

void MainWindow::fire()
{
    csys.fire();
}

void MainWindow::powerOut()
{
    csys.powerOut();
}

void MainWindow::help()
{
    //sends currently selected elevator help is being requested from to the csys
   string s = csys.help(ui->elevSelect->currentText().toInt());
   ui->consoleOut->append(QString::fromStdString(s));
}

void MainWindow::doorBlock()
{
    //sends the curently selected elevator whose doors will be blocked to the csys
    string s = csys.doorBlock(ui->elevSelect->currentText().toInt());
    ui->consoleOut->append(QString::fromStdString(s));
}

void MainWindow::stepTime()
{
    //tells the csys to step time
    string s = csys.stepTime();
    ui->consoleOut->append(QString::fromStdString(s));
}
