//
// Created by XPQ on 25-8-10.
//

#include "ui_MainWindow.h"
#include "include/mainwindow.h"
#include "include/utils/DialogUtils.h"
#include "include/utils/SQLiteUtils.h"
#include "include/utils/WindowUtils.h"
#include "include/utils/ConfigUtils.h"
#include "include/utils/CvImageUtils.h"
#include "include/utils/ImageUtils.h"
#include "include/utils/TesseractUtils.h"

#include <QPushButton>
#include <QIcon>
#include <QListWidgetItem>
#include <QDir>
#include <QUrl>
#include <QSqlError>
#include <QSqlQuery>
#include <QApplication>
#include <QPixmap>
#include <QDebug>
#include <QThread>
#include <QDesktopServices>
#include <iostream>
#include <string>
#include <map>
#include <QMessageBox>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

#include "include/helpwindow.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow) {
    ui->setupUi(this);

    this->setWindowIcon(QIcon(":logo/icons/run_icon_01.png"));
    setWindowTitle("猛兽钓鱼佬辅助记录程序(抖音:XPQ[71516345932])");

    ConfigUtils config;

    int windowWidth = config.getInt("Window", "width", 500);
    int windowHeight = config.getInt("Window", "height", 300);
    resize(windowWidth, windowHeight);

    imgRects["bait"] = config.getRect("ImageRects", "bait");
    imgRects["rod"] = config.getRect("ImageRects", "rod");
    imgRects["quality"] = config.getRect("ImageRects", "quality");

    ocrRects["name"] = config.getRect("OCRRects", "name");
    ocrRects["weight"] = config.getRect("OCRRects", "weight");
    ocrRects["bait_cnt"] = config.getRect("OCRRects", "bait_cnt");

    tessdata_path = config.getString("Paths", "tessdata", "./resource/tesseract").toStdString();

    baitThreshold = config.getDouble("Thresholds", "bait_tm", 0.9);
    rodThreshold = config.getDouble("Thresholds", "rod_tm", 0.9);
    qualityThreshold = config.getDouble("Thresholds", "quality_tm", 0.82);
    qualityMonitorThreshold = config.getDouble("Thresholds", "quality_monitor", 0.86);

    outerSleepMs = config.getInt("Delays", "outer_sleep", 2000);
    innerSleepMs = config.getInt("Delays", "inner_sleep", 800);
    innerTimeoutMs = config.getInt("Delays", "inner_timeout", 29000);

    if (!SQLiteUtils::connectToDatabase()) {
        DialogUtils::showWarning(this, "警告", "Failed to connect to database in constructor.");
    }

    initCustomComponents();
    loadFishData();
}

MainWindow::~MainWindow() {
    SQLiteUtils::closeDatabase();
    delete ui;
}

void MainWindow::initCustomComponents() {
    openHelpWindow();
    WindowUtils::setWindowTopMost(this);
    WindowUtils::moveToTopRight(this, 10, 10);
    ui->actionFixed->setChecked(true);
    ui->statusbar->showMessage("当前识别关闭，您可点击‘运行’按钮启动识别。", 0);

    connect(ui->actionFixed, &QAction::toggled, this, &MainWindow::on_actionFixed_toggled);
    connect(ui->actionCheck, &QAction::triggered, this, &MainWindow::on_action_check);
    connect(ui->actionHelp, &QAction::triggered, this, &MainWindow::on_action_help);
    connect(ui->actionOutput, &QAction::triggered, this, &MainWindow::on_action_output);
    connect(ui->actionEditJson, &QAction::triggered, this, &MainWindow::on_action_editConfig);
    connect(ui->btnTest, &QPushButton::clicked, this, &MainWindow::on_btnTest_clicked);
    connect(ui->btnRun, &QPushButton::clicked, this, &MainWindow::on_btnRun_clicked);
}

void MainWindow::on_actionFixed_toggled(bool checked) {
    if (checked) {
        WindowUtils::setWindowTopMost(this);
    } else {
        WindowUtils::cancelWindowTopMost(this);
    }
}

void MainWindow::on_action_help(bool checked) {
    openHelpWindow();
}

void MainWindow::openHelpWindow() {
    HelpWindow *helpDlg = new HelpWindow(this);
    helpDlg->show();
}

void MainWindow::startMonitoring() {
    initialBaitCnt = curBaitCnt();
    workerThread = new QThread(this);
    ui->statusbar->showMessage("正在运行，持续检查钓鱼情况。。。", 0);
    connect(workerThread, &QThread::started, [this]() {
        qDebug() << "startMonitoring";
        while (isRunning) {
            int current = curBaitCnt();

            qDebug() << "当前鱼饵数量:" << current << " | 初始数量:" << initialBaitCnt;
            if (current == initialBaitCnt - 1) {
                initialBaitCnt = current;

                ui->statusbar->showMessage("正在等待结果。。。", 0);

                QTime startTime = QTime::currentTime();
                while (isRunning) {
                    QVariantMap result = CvImageUtils::identify_item("品质", imgRects["quality"], "cv_model/images/model/quality/",
                                                                    QStringList() << "标准" << "非凡" << "稀有" << "史诗" << "传奇",
                                                                    qualityMonitorThreshold, nullptr, false);
                    if (!result.isEmpty() && result["status"].toString() == "ok") {
                        ui->statusbar->showMessage("鱼上钩了！正在为您识别，您可退出继续钓鱼。。。", 0);
                        QThread::msleep(2);
                        QMetaObject::invokeMethod(this, "indentifyData", Qt::QueuedConnection);
                        ui->statusbar->showMessage("正在运行，持续检查钓鱼情况。。。", 0);
                        break;
                    }
                    if (startTime.msecsTo(QTime::currentTime()) > innerTimeoutMs) {
                        ui->statusbar->showMessage("鱼跑掉了！", 0);
                        ui->statusbar->showMessage("正在运行，持续检查钓鱼情况。。。", 0);
                        break;
                    }
                    QThread::msleep(innerSleepMs);
                }
            } else {
                initialBaitCnt = current;
            }
            QThread::msleep(outerSleepMs);
        }
        workerThread->quit();
    });
    connect(this, &MainWindow::signalStop, [this]() { isRunning = false; });
    workerThread->start();
}

void MainWindow::stopMonitoring() {
    emit signalStop();
    if (workerThread) {
        workerThread->wait();
        delete workerThread;
        workerThread = nullptr;
    }
}

void MainWindow::on_btnRun_clicked() {
    if (isRunning == true) {
        ui->btnRun->setText("RUN");
        workerThread->quit();
        isRunning = false;
        ui->statusbar->showMessage("当前识别关闭，您可点击‘运行’按钮启动识别。", 0);
    } else {
        ui->btnRun->setText("CLOSE");
        startMonitoring();
        isRunning = true;
    }
}

void MainWindow::on_btnTest_clicked() {
    indentifyData();
}

int MainWindow::curBaitCnt() {
    QVariantMap result = TesseractUtils::identify_item("鱼饵", ocrRects["bait_cnt"], "number", tessdata_path, nullptr, false, "eng");
    int baitCnt = result.value("text").toInt();

    return baitCnt;
}

void MainWindow::loadFishData() {
    if (!SQLiteUtils::connectToDatabase()) {
        qDebug() << "Failed to connect to database for loading data.";
        return;
    }

    QSqlDatabase db = QSqlDatabase::database("fishing_log_connection");
    if (!db.isOpen()) {
        qDebug() << "错误: 数据库未打开，无法执行查询。";
        return;
    }

    if (ui->lwFishingLog) {
        ui->lwFishingLog->clear();
    }

    QSqlQuery query(db);
    if (!query.exec("SELECT id, fish_name, quality, weight, rod, bait, record_date FROM fish")) {
        DialogUtils::showWarning(this, "警告", QString("错误: 查询 'fish' 表失败: %1").arg(query.lastError().text()));
        return;
    }

    while (query.next()) {
        int id = query.value("id").toInt();
        QString fishName = query.value("fish_name").toString();
        QString quality = query.value("quality").toString();
        double weight = query.value("weight").toDouble();
        QString rod = query.value("rod").toString();
        QString bait = query.value("bait").toString();
        QString recordDate = query.value("record_date").toString().trimmed();

        addFishItemToList(id, fishName, quality, weight, rod, bait, recordDate);
    }
}

void MainWindow::addFishItemToList(int id, const QString& fishName, const QString& quality, double weight, const QString& rod, const QString& bait, const QString& recordDate) {
    const QString displayFormat = "yyyy-MM-dd HH:mm:ss";
    QDateTime dt = QDateTime::fromString(recordDate, displayFormat);
    QString dateText = dt.isValid() ? dt.toString(displayFormat) : recordDate;

    QString q = quality.isEmpty() ? "未知" : quality;
    QString name = fishName.isEmpty() ? "未命名" : fishName;
    QString weightStr = QString::number(weight, 'f', 2);
    QString itemText = QString("[%1]%2-%3(%4KG)").arg(dateText).arg(q).arg(name).arg(weightStr);

    QListWidgetItem *item = new QListWidgetItem(itemText);
    item->setData(Qt::UserRole, id);
    item->setToolTip(QString("鱼竿: %1\n鱼饵: %2").arg(rod).arg(bait));

    if (ui->lwFishingLog) {
        ui->lwFishingLog->addItem(item);

        int last = ui->lwFishingLog->count() - 1;
        if (last >= 0) {
            QListWidgetItem *it = ui->lwFishingLog->item(last);
            ui->lwFishingLog->setCurrentItem(it);
            ui->lwFishingLog->scrollToItem(it, QAbstractItemView::PositionAtBottom);
        }
    }

    qDebug().noquote() << QString("ID: %1, 文本: %2").arg(id).arg(itemText);
}

void MainWindow::indentifyData() {
    QVariantMap finalResults = indentify();
    qDebug() << finalResults;

    QVariantMap ocr = finalResults.value("ocr").toMap();
    QVariantMap tm = finalResults.value("tm").toMap();

    QString fish_name = ocr.value("name").toMap().value("text").toString();
    QString quality = tm.value("quality").toMap().value("label").toString();
    double weight = ocr.value("weight").toMap().value("value_double").toDouble();
    QString rod = tm.value("rod").toMap().value("label").toString();
    QString bait = tm.value("bait").toMap().value("label").toString();
    QString record_date = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");

    QSqlQuery query(QSqlDatabase::database(CONNECTION_NAME));
    query.prepare("INSERT INTO fish (fish_name, quality, weight, rod, bait, record_date) "
                  "VALUES (?, ?, ?, ?, ?, ?)");

    query.bindValue(0, fish_name);
    query.bindValue(1, quality);
    query.bindValue(2, weight);
    query.bindValue(3, rod);
    query.bindValue(4, bait);
    query.bindValue(5, record_date);

    if (!query.exec()) {
        qDebug() << "Error inserting data:" << query.lastError().text();
    } else {
        qDebug() << "Record inserted successfully.";
        int lastId = query.lastInsertId().toInt();
        addFishItemToList(lastId, fish_name, quality, weight, rod, bait, record_date);
    }
}

void MainWindow::on_action_check() {
    QStringList allMessages;
    QString resultString;
    QVariantMap fResults = indentify();

    if (fResults.contains("__error__")) {
        resultString = fResults["__error__"].toString();
    } else {
        if (fResults.contains("tm")) {
            QVariantMap tmMap = fResults["tm"].toMap();
            for (auto it = tmMap.constBegin(); it != tmMap.constEnd(); ++it) {
                QString key = it.key();
                QVariantMap item = it.value().toMap();

                QString itemType = item.value("itemType").toString();
                QString status = item.value("status").toString();
                QString label = item.value("label").toString();
                double score = item.value("score").toDouble();
                QString error = item.value("error").toString();

                QString msg;
                if (status == "ok") {
                    msg = QString("%1: %2 (匹配度: %3)")
                              .arg(itemType.isEmpty() ? key : itemType)
                              .arg(label)
                              .arg(QString::number(score, 'f', 3));
                } else if (status == "not_found") {
                    msg = QString("%1: 未检测到").arg(itemType.isEmpty() ? key : itemType);
                    if (score > 0.0) {
                        msg += QString(" (最佳得分: %1)").arg(QString::number(score, 'f', 3));
                    }
                } else {
                    msg = QString("%1: 识别出错").arg(itemType.isEmpty() ? key : itemType);
                    if (!error.isEmpty()) msg += QString(" (%1)").arg(error);
                }

                allMessages << msg;
            }
        }

        if (fResults.contains("ocr")) {
            QVariantMap ocrMap = fResults["ocr"].toMap();
            for (auto it = ocrMap.constBegin(); it != ocrMap.constEnd(); ++it) {
                QString key = it.key();
                QVariantMap item = it.value().toMap();

                QString text = item.value("text").toString();
                QString raw  = item.value("raw").toString();
                QString status = item.value("status").toString();
                QString error = item.value("error").toString();

                QString displayName = item.value("itemType").toString();
                if (displayName.isEmpty()) displayName = key;

                QString msg;
                if (status == "ok") {
                    QString show = text.isEmpty() ? raw : text;
                    msg = QString("%1: %2").arg(displayName).arg(show);
                } else if (status == "not_found") {
                    msg = QString("%1: 未检测到文本").arg(displayName);
                } else {
                    msg = QString("%1: OCR 错误").arg(displayName);
                    if (!error.isEmpty()) msg += QString(" (%1)").arg(error);
                }

                allMessages << msg;
            }
        }

        resultString = "检测结果:\n\n";
        if (allMessages.isEmpty()) {
            resultString += "没有找到任何有效的识别信息。";
        } else {
            resultString += allMessages.join("\n");
        }
    }
    DialogUtils::showInformation(this, "检测结果", resultString);
}

QVariantMap MainWindow::indentify() {
    QVariantMap finalResults;
    QVariantMap tmResults;
    QVariantMap ocrResults;

    try {
        QPixmap full = ImageUtils::captureFullScreenPixmap();
        QString saved = ImageUtils::savePixmapToCache(full, "session");
        if (!saved.isEmpty()) {
            qDebug() << "Saved session capture to:" << saved;
        }

        tmResults["bait"] = CvImageUtils::identify_item("鱼饵", imgRects["bait"], "cv_model/images/model/bait/",
                                                       QStringList() << "蔓越莓" << "蓝莓" << "橡果" << "蘑菇" << "蜂巢蜜",
                                                       baitThreshold, &full, false);

        tmResults["rod"] = CvImageUtils::identify_item("鱼竿", imgRects["rod"], "cv_model/images/model/rod/",
                                                       QStringList() << "树枝" << "新竹" << "金波" << "山楂" << "玉竹" << "金潮",
                                                       rodThreshold, &full, false);

        tmResults["quality"] = CvImageUtils::identify_item("品质", imgRects["quality"], "cv_model/images/model/quality/",
                                                           QStringList() << "标准" << "非凡" << "稀有" << "史诗" << "传奇",
                                                           qualityThreshold, &full, false);
        finalResults["tm"] = tmResults;

        ocrResults["bait"]   = TesseractUtils::identify_item("鱼饵", ocrRects["bait_cnt"], "number", tessdata_path, &full, false);
        ocrResults["weight"] = TesseractUtils::identify_item("重量", ocrRects["weight"], "text", tessdata_path, &full, false);
        ocrResults["name"]   = TesseractUtils::identify_item("名字", ocrRects["name"], "text", tessdata_path, &full, false);
        finalResults["ocr"] = ocrResults;

    } catch (const std::exception &e) {
        finalResults["__error__"] = QString("识别过程出现异常: %1").arg(e.what());
    } catch (...) {
        finalResults["__error__"] = QString("识别过程出现未知异常");
    }

    return cleanFinalResults(finalResults);
}

QVariantMap MainWindow::cleanFinalResults(const QVariantMap &finalResults) {
    QVariantMap out = finalResults;

    if (!out.contains("ocr")) {
        return out;
    }

    QVariantMap ocrMap = out["ocr"].toMap();

    const QStringList baitKeys = { "bait_cnt", "bait" };
    const QString weightKey = "weight";

    auto cleanToIntegerString = [](const QString &input) -> QString {
        QString res;
        for (QChar c : input) {
            ushort u = c.unicode();
            if (u >= 0xFF10 && u <= 0xFF19) {
                res.append(QChar('0' + (u - 0xFF10)));
                continue;
            }
            if (c.isDigit()) {
                res.append(c);
                continue;
            }
        }
        return res;
    };

    auto cleanToFloatString = [](const QString &input) -> QString {
        QString res;
        bool dotSeen = false;
        for (QChar c : input) {
            ushort u = c.unicode();
            if (u >= 0xFF10 && u <= 0xFF19) {
                res.append(QChar('0' + (u - 0xFF10)));
                continue;
            }
            if (u == 0xFF0E) {
                if (!dotSeen) {
                    res.append('.');
                    dotSeen = true;
                }
                continue;
            }
            if (c == '.' && !dotSeen) {
                res.append('.');
                dotSeen = true;
                continue;
            }
            if (c.isDigit()) {
                res.append(c);
                continue;
            }
        }
        if (res.startsWith('.')) res.prepend('0');
        if (res.endsWith('.')) res.chop(1);

        return res;
    };
    for (const QString &k : baitKeys) {
        if (!ocrMap.contains(k)) continue;
        QVariantMap item = ocrMap[k].toMap();
        QString src = item.value("text").toString();
        if (src.isEmpty()) src = item.value("raw").toString();
        QString cleaned = cleanToIntegerString(src);
        item["text"] = cleaned;
        item["value_int"] = cleaned.isEmpty() ? 0 : cleaned.toInt();
        ocrMap[k] = item;
    }
    if (ocrMap.contains(weightKey)) {
        QVariantMap item = ocrMap[weightKey].toMap();
        QString src = item.value("text").toString();
        if (src.isEmpty()) src = item.value("raw").toString();
        QString cleaned = cleanToFloatString(src);
        item["text"] = cleaned;
        item["value_double"] = cleaned.isEmpty() ? 0.0 : cleaned.toDouble();
        ocrMap[weightKey] = item;
    }
    out["ocr"] = ocrMap;
    return out;
}

void MainWindow::on_action_output() {
    QString csvOutputFileName = DialogUtils::getSaveFileName(this, "保存到CSV文件", "", "CSV File(*.csv)");
    saveFishDataToCSV(csvOutputFileName);
}

void MainWindow::saveFishDataToCSV(const QString &filePath) {
    if (!SQLiteUtils::connectToDatabase()) {
        qDebug() << "Failed to connect to database for saving data.";
        return;
    }

    QSqlDatabase db = QSqlDatabase::database("fishing_log_connection");
    if (!db.isOpen()) {
        qDebug() << "错误: 数据库未打开，无法执行查询。";
        return;
    }

    QSqlQuery query(db);
    if (!query.exec("SELECT id, fish_name, quality, weight, rod, bait, record_date FROM fish")) {
        DialogUtils::showWarning(this, "警告", QString("错误: 查询 'fish' 表失败: %1").arg(query.lastError().text()));
        return;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        DialogUtils::showWarning(this, "警告", QString("错误: 无法打开文件 '%1' 进行写入。").arg(filePath));
        return;
    }

    QTextStream out(&file);

    out.setGenerateByteOrderMark(true);

    out << "ID,鱼名,品质,重量,鱼竿,鱼饵,记录日期\n";

    while (query.next()) {
        int id = query.value("id").toInt();
        QString fishName = query.value("fish_name").toString();
        QString quality = query.value("quality").toString();
        double weight = query.value("weight").toDouble();
        QString rod = query.value("rod").toString();
        QString bait = query.value("bait").toString();
        QString recordDate = query.value("record_date").toString().trimmed();

        out << id << ","
            << "\"" << fishName.replace("\"", "\"\"") << "\","
            << "\"" << quality.replace("\"", "\"\"") << "\","
            << weight << ","
            << "\"" << rod.replace("\"", "\"\"") << "\","
            << "\"" << bait.replace("\"", "\"\"") << "\","
            << "\"" << recordDate.replace("\"", "\"\"") << "\"\n";
    }

    file.close();

    DialogUtils::showInformation(this, "信息", QString("数据已成功保存到 '%1'。").arg(filePath));
}

void MainWindow::on_action_editConfig() {
    const QString appDir = QCoreApplication::applicationDirPath();
    const QString configPath = QDir(appDir).filePath("resource/config.ini");
    QFileInfo configFile(configPath);
    if (!configFile.exists() || !configFile.isFile()) {
        QMessageBox::warning(this, "错误",
                             QString("配置文件未找到，请检查路径：\n%1").arg(configPath));
        return;
    }
    const bool success = QDesktopServices::openUrl(QUrl::fromLocalFile(configPath));
    if (!success) {
        QMessageBox::critical(this, "打开失败",
                                "无法使用系统默认编辑器打开该配置文件。");
    }
}