//
// Created by XPQ on 2025/11/7.
//

// You may need to build the project (run Qt uic code generator) to get "ui_HelpWindow.h" resolved

#include "include/helpwindow.h"
#include "ui_HelpWindow.h"
#include <QPixmap>
#include <QLabel>
#include <QDesktopServices>
#include <QUrl>

QString InformationContext = R"(
各位猛兽们好哇！
感谢各位使用本程序！
在使用之前，我想下面这些信息需要猛兽们了解一下：
/* --- 声明 --- */
1.  本程序完全免费。
2.  程序按“原样”提供，不承担任何因使用导致的损失或后果，使用者自行承担风险。
3.  程序仅对本地屏幕截屏进行图像识别，不会操作游戏或上传个人文件（程序不联网）。
4. 作者为QT初学者，做的可能不是很好，但是经过作者的不懈努力后识别准确率已经很高了，基本漏不掉几个鱼。
5. 如果你感觉做的不好或者是疑问这东西有什么用，制作不易勿喷！(´;︵;`)
/* --- 说明 --- */
1. 本程序用于猛兽派对钓鱼数据的截屏监控与识别并保存识别结果以便统计。
2. 运行前必须调整配置文件（截屏区域、模板路径、阈值等）以适配不同界面。
3. 若电脑分辨率为 2560×1600 可直接使用，其他分辨率需手动调整配置以保证准确识别。
4. 目前未适配寻常、接骨、图腾等鱼竿（因为作者没有这些鱼竿）。
5. 自动截图和临时图像保存在 resource/cache/images。
6. 感兴趣的猛兽们可以查看程序源代码。
img:<information/images/information/douyin_qr_code.jpg>
)";

HelpWindow::HelpWindow(QWidget* parent) :
    QDialog(parent), ui(new Ui::HelpWindow)
{
    ui->setupUi(this);
    resize(650, 600);

    initCustomComponents();
}

HelpWindow::~HelpWindow()
{
    delete ui;
}

void HelpWindow::initCustomComponents()
{
    QFont font = ui->tbInformation->font();
    font.setPixelSize(16);
    ui->tbInformation->setFont(font);

    ui->tbInformation->setReadOnly(true);
    ui->tbInformation->setOpenExternalLinks(false);

    connect(ui->pushButton, &QPushButton::clicked, this, []() {
        QDesktopServices::openUrl(QUrl("https://github.com/XPQ2025/PAFishingRecord"));
    });

    connect(ui->pushButton_2, &QPushButton::clicked, this, []() {
        QDesktopServices::openUrl(QUrl("https://www.douyin.com/user/MS4wLjABAAAAhQqFQBM6a5Rh8t72t6f3XO-crPiRM3jPzSEg7mh-_sXgi7-643M5-EYUE-ZWfftU?from_tab_name=main"));
    });

    updateTbInformation();
}

void HelpWindow::updateTbInformation()
{
    QString htmlContent = "<html><body>";
    QStringList lines = InformationContext.split('\n');
    const int targetWidth = 300; // 图片显示宽度，按比例缩放

    for (const QString &line : lines) {
        QString trimmedLine = line.trimmed();
        if (trimmedLine.isEmpty()) continue;

        if (trimmedLine.startsWith("img:<")) {
            QString imagePath = trimmedLine.mid(5, trimmedLine.length() - 6);
            QString resourcePath = ":/" + imagePath;
            QPixmap pixmap(resourcePath);
            if (!pixmap.isNull()) {
                htmlContent += QString("<img src=\"%1\" width=\"%2\" style=\"display: block; margin-left: auto; margin-right: auto;\" />")
                               .arg(resourcePath).arg(targetWidth);
            } else {
                htmlContent += "<p>图片加载失败: " + resourcePath + "</p>";
            }
        } else {
            htmlContent += "<p>" + trimmedLine + "</p>";
        }
    }

    htmlContent += "</body></html>";
    ui->tbInformation->setHtml(htmlContent);
}

