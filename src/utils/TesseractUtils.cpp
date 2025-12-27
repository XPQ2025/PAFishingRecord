//
// Created by XPQ on 2025/11/2.
//

#include "include/utils/TesseractUtils.h"
#include "include/utils/ImageUtils.h"
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <QRegularExpression>
#include <QBuffer>

static QString ocrTextFromPngBytes(const QByteArray &pngBytes, const std::string &tessdata_path) {
    tesseract::TessBaseAPI api;
    if (api.Init(tessdata_path.c_str(), "chi_sim") != 0) {
        return QString("Failed to initialize Tesseract.");
    }
    Pix* image = pixReadMem(reinterpret_cast<const l_uint8*>(pngBytes.constData()), pngBytes.size());
    if (!image) {
        api.End();
        return QString("Failed to load image from memory.");
    }
    api.SetImage(image);
    char* outText = api.GetUTF8Text();
    QString result = QString::fromUtf8(outText ? outText : "");
    delete[] outText;
    api.End();
    pixDestroy(&image);
    return result.trimmed();
}

static QString ocrNumberFromPngBytes(const QByteArray &pngBytes, const std::string &tessdata_path) {
    tesseract::TessBaseAPI api;
    if (api.Init(tessdata_path.c_str(), "eng") != 0) {
        return QString("Failed to initialize Tesseract.");
    }
    api.SetVariable("tessedit_char_whitelist", "0123456789");
    api.SetPageSegMode(tesseract::PSM_SINGLE_LINE);
    Pix* image = pixReadMem(reinterpret_cast<const l_uint8*>(pngBytes.constData()), pngBytes.size());
    if (!image) {
        api.End();
        return QString("Failed to load image from memory.");
    }
    api.SetImage(image);
    char* outText = api.GetUTF8Text();
    QString result = QString::fromUtf8(outText ? outText : "");
    delete[] outText;
    api.End();
    pixDestroy(&image);
    return result.trimmed();
}

QVariantMap TesseractUtils::identify_item(const QString& identificationName,
                                          const QRect& rect,
                                          const std::string& ocrType,
                                          const std::string& tessdata_path,
                                          const QPixmap* fullPixmap,
                                          bool saveFullToCache,
                                          const QString& cachePrefix) {
    Q_UNUSED(identificationName);
    QVariantMap item;
    try {
        QPixmap localFull;
        const QPixmap* usePixmap = fullPixmap;
        if (!usePixmap) {
            localFull = ImageUtils::captureFullScreenPixmap();
            usePixmap = &localFull;
            if (saveFullToCache && !localFull.isNull()) {
                QString saved = ImageUtils::savePixmapToCache(localFull, cachePrefix);
                if (!saved.isEmpty()) item["cached_fullpath"] = saved;
            }
        }
        if (!usePixmap || usePixmap->isNull()) {
            item["status"] = "error";
            item["text"] = QString();
            item["raw"] = QString();
            item["error"] = QString("empty_pixmap");
            return item;
        }
        QByteArray png = ImageUtils::croppedPixmapToPngBytes(*usePixmap, rect);
        if (png.isEmpty()) {
            item["status"] = "error";
            item["text"] = QString();
            item["raw"] = QString();
            item["error"] = QString("crop_failed");
            return item;
        }
        QString raw;
        if (ocrType == "number") {
            raw = ocrNumberFromPngBytes(png, tessdata_path);
        } else {
            raw = ocrTextFromPngBytes(png, tessdata_path);
        }
        QString clean = raw;
        clean.replace('\r', ' ');
        clean.replace('\n', ' ');
        clean.replace(QRegularExpression("\\s+"), " ");
        clean = clean.trimmed();
        item["text"] = clean;
        item["raw"] = raw;
        item["status"] = clean.isEmpty() ? "not_found" : "ok";
        item["error"] = QString();
    } catch (const std::exception &e) {
        item["status"] = "error";
        item["text"] = QString();
        item["raw"] = QString();
        item["error"] = QString::fromUtf8(e.what());
    } catch (...) {
        item["status"] = "error";
        item["text"] = QString();
        item["raw"] = QString();
        item["error"] = QString("unknown_exception");
    }
    return item;
}

QVariantMap TesseractUtils::identify_item_from_imagepath(const QString& identificationName,
                                                         const QRect& rect,
                                                         const std::string& ocrType,
                                                         const std::string& tessdata_path,
                                                         const QString& imagePath) {
    QPixmap pix = ImageUtils::loadPixmapFromPath(imagePath);
    return identify_item(identificationName, rect, ocrType, tessdata_path, &pix, false, QString());
}