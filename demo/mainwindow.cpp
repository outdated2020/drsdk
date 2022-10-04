#include "mainwindow.h"
#include <QFileDialog>
#include "DRSDK.h"

MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    if (m_pPlayer) {
        DRSDK_DeletePlayer(m_pPlayer);
    }
    delete ui;
}

void MainWindow::on_actionPlay_triggered()
{
    if (!m_pPlayer) {
        m_pPlayer = DRSDK_CreatePlayer();

        m_pPlayer->setWindow(reinterpret_cast<const void*>(ui->widget->winId()));

        m_pPlayer->init();
    }
}

void MainWindow::on_actionSelect_triggered()
{
    QString selectFile = QFileDialog::getOpenFileName(this, tr("SelectMediaFile"), "./", 
        tr("Media File (*.*)"));

    ui->listWidget->addItem(selectFile);
}

void MainWindow::on_actionExit_triggered()
{
    this->close();
}