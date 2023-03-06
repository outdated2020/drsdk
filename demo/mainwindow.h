#include <QMainWindow>
#include "ui_mainwindow.h"

#include "DRPlayer.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = 0);
    ~MainWindow();

private slots:
    void on_actionExit_triggered();
    void on_actionPlay_triggered();
    void on_actionSelect_triggered();

    void on_listWidgetItemDlk_triggered(QListWidgetItem* item);

private:
    void updateWaveForm();

private:
    std::shared_ptr<drsdk::IDRPlayer> m_pPlayer = nullptr;

private:
    Ui::MainWindow* ui;
};