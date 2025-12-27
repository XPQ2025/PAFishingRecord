//
// Created by XPQ on 2025/11/2.
//

#include "include/utils/screenutils.h"
#include <QScreen>
#include <QDebug>
#include <QWindow>

void ScreenUtils::printScreenInfo(QWidget *widget) {
    QScreen *screen = nullptr;
    if (widget && widget->windowHandle()) {
        screen = widget->windowHandle()->screen();
    } else {
        screen = QGuiApplication::primaryScreen();
    }

    if (screen) {
        QRect geometry = screen->geometry();
        qreal pixelRatio = screen->devicePixelRatio();

        qDebug() << "--- Screen Information ---";
        qDebug() << "Screen Name:" << screen->name();
        qDebug() << "Logical Resolution:" << geometry.width() << "x" << geometry.height();
        qDebug() << "Device Pixel Ratio (Scale Factor):" << pixelRatio;
        qDebug() << "Physical Resolution:" << geometry.width() * pixelRatio << "x" << geometry.height() * pixelRatio;
        qDebug() << "--------------------------";
    } else {
        qDebug() << "Could not retrieve screen information.";
    }
}

void ScreenUtils::printAllScreenResolutions() {
    const QList<QScreen *> screens = QGuiApplication::screens();
    for (int i = 0; i < screens.size(); ++i) {
        QScreen *screen = screens.at(i);
        QRect geometry = screen->geometry();
        qreal pixelRatio = screen->devicePixelRatio();

        qDebug() << "--- Screen" << i + 1 << "---";
        qDebug() << "  Name:" << screen->name();
        qDebug() << "  Logical Resolution:" << geometry.width() << "x" << geometry.height();
        qDebug() << "  Device Pixel Ratio:" << pixelRatio;
        qDebug() << "  Physical Resolution:" << geometry.width() * pixelRatio << "x" << geometry.height() * pixelRatio;
        qDebug() << "--------------------";
    }
}