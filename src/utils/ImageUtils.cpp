//
// Created by XPQ on 2025/11/3.
//

#include "include/utils/ImageUtils.h"
#include <QScreen>
#include <QGuiApplication>
#include <QDir>
#include <QBuffer>
#include <QDateTime>

namespace ImageUtils {

    QPixmap captureFullScreenPixmap() {
        QScreen* screen = QGuiApplication::primaryScreen();
        if (!screen) return QPixmap();
        return screen->grabWindow(0);
    }

    QString savePixmapToCache(const QPixmap& pixmap, const QString& baseNamePrefix) {
        if (pixmap.isNull()) return QString();
        QString cacheDir = QDir::currentPath() + "/resource/cache/images";
        QDir().mkpath(cacheDir);
        QString timeStr = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_zzz");
        QString filename = QString("%1_%2.png").arg(baseNamePrefix).arg(timeStr);
        QString fullPath = QDir(cacheDir).filePath(filename);
        if (pixmap.save(fullPath, "PNG")) return fullPath;
        return QString();
    }

    QPixmap loadPixmapFromPath(const QString& path) {
        QPixmap p;
        p.load(path);
        return p;
    }

    QByteArray croppedPixmapToPngBytes(const QPixmap& fullPixmap, const QRect& region) {
        QByteArray byteArray;
        if (fullPixmap.isNull()) return byteArray;
        QRect bounded = region.intersected(fullPixmap.rect());
        if (bounded.isEmpty()) return byteArray;
        QPixmap cropped = fullPixmap.copy(bounded);
        QBuffer buffer(&byteArray);
        buffer.open(QIODevice::WriteOnly);
        cropped.save(&buffer, "PNG");
        buffer.close();
        return byteArray;
    }

}
