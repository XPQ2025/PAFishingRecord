//
// Created by XPQ on 25-8-10.
//

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "utils/TesseractUtils.h"


QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

    ~MainWindow() override;

private:
    Ui::MainWindow *ui;

    void initCustomComponents();  // 自定义初始化
    void on_actionFixed_toggled(bool checked);
void on_action_help(bool checked);
void on_action_editConfig();
void openHelpWindow();
void on_btnRun_clicked();
    int curBaitCnt();
    void loadFishData();
void addFishItemToList(int id, const QString& fishName, const QString& quality, double weight, const QString& rod,
                       const QString& bait, const QString& recordDate);
void on_action_check();

void updateStatusBar();
void extractMessages(const QVariantMap& data, QStringList& messages);
QVariantMap cleanFinalResults(const QVariantMap& finalResults);
void on_action_output();
void saveFishDataToCSV(const QString& filePath);
std::map<std::string, QRect> imgRects;
    std::map<std::string, QRect> ocrRects;
    std::string tessdata_path;

    double baitThreshold;
    double rodThreshold;
    double qualityThreshold;
    double qualityMonitorThreshold;

    int outerSleepMs;
    int innerSleepMs;
    int innerTimeoutMs;

    int initialBaitCnt;
    bool isRunning = false;
    QThread *workerThread;
    void startMonitoring();  // 开始监测的函数
    void stopMonitoring();   // 停止监测

    signals:
        void signalStop();  // 信号，用于停止线程
    private slots:
        void on_btnTest_clicked();
        void indentifyData();
        QVariantMap indentify();
};


#endif //MAINWINDOW_H
