#include <QMainWindow>
#include "ui_mainwindow.h"

#include "DRPlayer.h"
#include "DRMsgDef.h"
#include "DRListener.h"

using msgCb = std::function<void(std::shared_ptr<drsdk::DRMsgBaseCbInfo> cbInfo)>;

class DemoListener : public drsdk::IDRListener {
public:

    void setCallback(msgCb cb) {
        m_cb = cb;
    }

    virtual void onInfo(std::shared_ptr<drsdk::DRMsgBaseCbInfo> cbInfo) override {
        m_cb(cbInfo);
    }

    virtual void onError() override {
        return;
    }

private:
    msgCb m_cb;
};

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
    void setupWaveForm();
    void updateWaveForm(const std::vector<double>& data);

private:
    std::shared_ptr<drsdk::IDRPlayer> m_pPlayer = nullptr;
    std::shared_ptr<DemoListener> m_listener = nullptr;

private:
    Ui::MainWindow* ui;
};