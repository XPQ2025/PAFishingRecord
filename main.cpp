#include <QApplication>
#include <QMessageBox>
#include "include/mainwindow.h"
#include "include/utils/SQLiteUtils.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    if (!SQLiteUtils::connectToDatabase()) {
        QMessageBox::critical(nullptr, "数据库错误", "无法连接到数据库，程序即将退出。");
        return 1;
    }
    MainWindow window;
    window.show();
    return app.exec();
}
