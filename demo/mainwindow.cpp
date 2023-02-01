#include "mainwindow.h"
#include <QFileDialog>
#include "DRSDK.h"

MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->widget->setUpdatesEnabled(false);

    connect(ui->listWidget, SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(on_listWidgetItemDlk_triggered(QListWidgetItem*)));
}

MainWindow::~MainWindow()
{
    if (m_pPlayer) {
        DRSDK_DeletePlayer(m_pPlayer);
    }
    delete ui;

    if (m_pPlayer) {
        m_pPlayer->stop();
        m_pPlayer = nullptr;
    }
}

void MainWindow::on_actionPlay_triggered()
{
    if (!m_pPlayer) {
        m_pPlayer = DRSDK_CreatePlayer();

        m_pPlayer->setWindow(reinterpret_cast<const void*>(ui->widget->winId()));

        m_pPlayer->init();
    }

    QListWidgetItem* iter = nullptr;
    auto itemCount = ui->listWidget->count();
    for (int i = 0; i < itemCount; i++) {
        iter = ui->listWidget->item(i);
        if (iter->isSelected()) {
            break;
        }
    }

    drsdk::DRRect<float> rect = {};
    m_pPlayer->setPlaySource(iter->text().toStdString().c_str(), rect);

    m_pPlayer->play();
}

void MainWindow::on_actionSelect_triggered()
{
    QString selectFile = QFileDialog::getOpenFileName(this, tr("SelectMediaFile"), "./", 
        tr("Media File (*.*)"));

    ui->listWidget->addItem(selectFile);
}

void MainWindow::on_listWidgetItemDlk_triggered(QListWidgetItem* item)
{
	if (!m_pPlayer) {
		m_pPlayer = DRSDK_CreatePlayer();

		m_pPlayer->setWindow(reinterpret_cast<const void*>(ui->widget->winId()));

		m_pPlayer->init();
	}

	drsdk::DRRect<float> rect = {};
	m_pPlayer->setPlaySource(item->text().toStdString().c_str(), rect);
	m_pPlayer->play();
}

void MainWindow::on_actionExit_triggered()
{
    this->close();
}