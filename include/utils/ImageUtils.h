//
// Created by XPQ on 2025/11/3.
//

#ifndef MODEL_IMAGEUTILS_H
#define MODEL_IMAGEUTILS_H


#pragma once

#include <QPixmap>
#include <QString>
#include <QByteArray>

namespace ImageUtils {
    /**
     * @brief 捕获整张屏幕（返回 QPixmap）
     * @return 返回捕获的 QPixmap。
     */
    // 捕获整张屏幕（返回 QPixmap）
    QPixmap captureFullScreenPixmap();

    /**
     * @brief 保存 QPixmap 到 resource/cache/images，返回保存的绝对路径（失败返回空）
     * @param pixmap 要保存的 QPixmap。
     * @param baseNamePrefix 基础名称前缀，默认值为 "screenshot"。
     * @return 返回保存的绝对路径，失败返回空 QString。
     */
    // 保存 QPixmap 到 resource/cache/images，返回保存的绝对路径（失败返回空）
    QString savePixmapToCache(const QPixmap& pixmap, const QString& baseNamePrefix = "screenshot");

    /**
     * @brief 从路径加载 QPixmap（失败返回空 pixmap）
     * @param path 图像的路径。
     * @return 返回加载的 QPixmap，失败返回空 QPixmap。
     */
    // 从路径加载 QPixmap（失败返回空 pixmap）
    QPixmap loadPixmapFromPath(const QString& path);

    /**
     * @brief 从一个 fullPixmap 按区域裁剪并返回 PNG 内存字节（便于传给 Tesseract）
     * @param fullPixmap 完整的 QPixmap。
     * @param region 要裁剪的区域。
     * @return 返回裁剪后的 PNG 字节数组。
     */
    // 从一个 fullPixmap 按区域裁剪并返回 PNG 内存字节（便于传给 Tesseract）
    QByteArray croppedPixmapToPngBytes(const QPixmap& fullPixmap, const QRect& region);
}



#endif //MODEL_IMAGEUTILS_H