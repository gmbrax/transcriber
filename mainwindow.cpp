#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->dial->setValue(500000);
    ui->lcdNumber->display(MapPlaySpeed(ui->dial->value()));
    ui->horizontalSlider->setRange(0, 300000);
    ui->horizontalSlider->setValue(0);
    ui->timeEdit->setDisplayFormat("mm:ss");
    ui->timeEdit->setTime(QTime(0,5,0));
    ui->timeEdit_2->setDisplayFormat("mm:ss");
    ui->timeEdit_2->setTime(QTime(0,0,0));

    QShortcut *resetSpeed = new QShortcut(QKeySequence(Qt::Key_F12), this);
    connect(resetSpeed, &QShortcut::activated, this, [this](){
        ui->dial->setValue(500000);
        ui->statusbar->showMessage("Speed reset to 1.0x (F12)", 2000);
    });

    QShortcut *increaseSpeed = new QShortcut(QKeySequence(Qt::Key_PageUp),this);
    connect(increaseSpeed, &QShortcut::activated, this,[this](){
        double currentSpeed = std::round((MapPlaySpeed(ui->dial->value()) * 10.0)) / 10.0;
        double newSpeed = std::round((currentSpeed + 0.1) * 10.0) / 10.0;



        int dialValue = MapSpeedToDial(newSpeed);

        qDebug() << "Target speed:" << newSpeed;
        qDebug() << "Dial value:" << dialValue;
        qDebug() << "Actual speed:" << MapPlaySpeed(dialValue);

        ui->dial->setValue(dialValue);

        ui->statusbar->showMessage("Speed increased + 0.1",2000);
    });

    QShortcut *decreaseSpeed = new QShortcut(QKeySequence(Qt::Key_PageDown),this);
    connect(decreaseSpeed, &QShortcut::activated, this,[this](){
        double currentSpeed = std::round(MapPlaySpeed(ui->dial->value()) * 10.0) / 10.0;
        double newSpeed = std::round((currentSpeed - 0.1) * 10.0 ) / 10.0;
        int dialValue = MapSpeedToDial(newSpeed);
        qDebug() << "Target speed:" << newSpeed;
        qDebug() << "Dial value:" << dialValue;
        qDebug() << "Actual speed:" << MapPlaySpeed(dialValue);

        ui->dial->setValue(dialValue);

        ui->statusbar->showMessage("Speed decreased - 0.1",2000);
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}



void MainWindow::on_actionExit_Application_triggered()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this,"Exit","Are You sure?",QMessageBox::Yes|QMessageBox::No);
    if (reply == QMessageBox::Yes){QApplication::quit();}
}

int MainWindow::MapSpeedToDial(double speed){
    if (speed < 0.01) speed = 0.01;
    if (speed > 10.0) speed = 10.0;

    double logSpeed = std::log10(speed);
    if(speed <= 1.0){
        double logMin = std::log10(0.01);
        double logMax = std::log10(1.0);
        double normalized = (logSpeed - logMin) / (logMax - logMin);
        return static_cast<int> (normalized * 500000);
    } else{
        double logMin = std::log10(1.0);
        double logMax = std::log10(10.0);
        double normalized = (logSpeed - logMin) / (logMax - logMin);
        return static_cast<int>(500000+ normalized * 500000);
    }

}

double MainWindow::MapPlaySpeed(int dialValue){

    double logMin, logMax, Normalized;
    if (dialValue <=500000){
        logMin = std::log10(0.01);
        logMax = std::log10(1.0);
        Normalized = dialValue /500000.0;

    }else{
        logMin = std::log10(1.0);
        logMax = std::log10(10.0);
        Normalized = (dialValue - 500000) / 500000.0;

    }

    double logSpeed = logMin + Normalized * (logMax - logMin);
    return std::pow(10.0,logSpeed);
}

void MainWindow::on_dial_valueChanged(int value)
{
    double speed = MapPlaySpeed(value);
    ui->lcdNumber->display(speed);

}


void MainWindow::on_horizontalSlider_valueChanged(int value)
{
    QTime currentTime = QTime(0,0).addMSecs(value);
    ui->timeEdit_2->setTime(currentTime);
}

