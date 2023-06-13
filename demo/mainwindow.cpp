#include "mainwindow.h"
#include <QFileDialog>
#include <cmath>
#include "DRSDK.h"

MainWindow::MainWindow(QWidget* parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->widget->setUpdatesEnabled(false);

    connect(ui->listWidget, SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(on_listWidgetItemDlk_triggered(QListWidgetItem*)));

    setupWaveForm();
    updateWaveForm(std::vector<double>());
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

        m_listener = std::make_shared<DemoListener>();

        m_listener->setCallback([this](std::shared_ptr<drsdk::DRMsgBaseCbInfo> msg)->void {
            if (msg->type == drsdk::DRMsgCbType::DRMsgCbType_AudioFreq) {
                auto freqInfo = std::reinterpret_pointer_cast<drsdk::DRMsgAudioFreqCbInfo>(msg);
                updateWaveForm(freqInfo->fftData);
            }
            });

        m_pPlayer->setListener(m_listener);
	}

	drsdk::DRRect<float> rect = {};
	m_pPlayer->setPlaySource(item->text().toStdString().c_str(), rect);
	m_pPlayer->play();
}

void MainWindow::setupWaveForm()
{
    ui->widget_2->addGraph();
    ui->widget_2->graph(0)->setPen(QPen(Qt::blue));
    ui->widget_2->graph(0)->setBrush(QColor(255, 255, 0));
	ui->widget_2->xAxis->setLabel("x");
	ui->widget_2->yAxis->setLabel("y");
    ui->widget_2->xAxis->setRange(0, 48000);
    ui->widget_2->yAxis->setRange(-100, 100);
}

void MainWindow::updateWaveForm(const std::vector<double>& data)
{
    if (data.empty()) {
        return;
    }

    QVector<double> dataX, dataY;

    dataX.reserve(2048);
    dataY.reserve(2048);

	for (int i = 0; i < 2048; ++i) {
		dataX.push_back(48000 * i / 2048 / 2);
        dataY.push_back(data[i]);
	}

	ui->widget_2->graph(0)->setData(dataX, dataY);

	ui->widget_2->replot(QCustomPlot::RefreshPriority::rpQueuedRefresh);
}

void MainWindow::on_actionExit_triggered()
{
    this->close();
}
