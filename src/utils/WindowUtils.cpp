//
// Created by xupan on 2025/11/1.
//

#include "include/utils/windowutils.h"
#include <QScreen>
#include <QGuiApplication>
#include <QDebug>
#include <QWindow>

void WindowUtils::setWindowTopMost(QWidget *widget) {
    if (!widget) return;
    widget->setWindowFlags(widget->windowFlags() | Qt::WindowStaysOnTopHint);
    widget->show();
}

void WindowUtils::cancelWindowTopMost(QWidget *widget) {
    if (!widget) return;
    widget->setWindowFlags(widget->windowFlags() & ~Qt::WindowStaysOnTopHint);
    widget->show();
}

void WindowUtils::moveToTopRight(QWidget *widget, int xOffset, int yOffset) {
    if (!widget) return;

    QScreen *screen = nullptr;
    if (widget->windowHandle()) {
        screen = widget->windowHandle()->screen();
    } else {
        screen = QGuiApplication::primaryScreen();
    }

    if (screen) {
        const QRect availableGeometry = screen->availableGeometry();
        int x = availableGeometry.x() + availableGeometry.width() - widget->width() - xOffset;
        int y = availableGeometry.y() + yOffset;
        widget->move(x, y);
    } else {
        qDebug() << "Could not move window to top right as screen information is unavailable.";
    }
}