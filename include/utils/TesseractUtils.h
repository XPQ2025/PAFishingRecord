//
// Created by XPQ on 2025/11/2.
//

#ifndef TESSERACTOCR_H
#define TESSERACTOCR_H

#include <QVariantMap>
#include <QPixmap>
#include <QString>
#include <string>

class TesseractUtils {
public:
    /**
     * @brief 使用 Tesseract OCR 识别指定区域的项目。
     * @param identificationName 识别的名称。
     * @param rect 要识别的矩形区域。
     * @param ocrType OCR 类型，默认值为 "text"。
     * @param tessdata_path tessdata 的路径，默认为空字符串。
     * @param fullPixmap 完整的 QPixmap 指针，默认值为 nullptr。
     * @param saveFullToCache 是否将完整图像保存到缓存，默认值为 false。
     * @param cachePrefix 缓存的前缀，默认为空 QString。
     * @return 返回识别结果的 QVariantMap。
     */
    static QVariantMap identify_item(
        const QString& identificationName,
        const QRect& rect,
        const std::string& ocrType = std::string("text"),
        const std::string& tessdata_path = std::string(),
        const QPixmap* fullPixmap = nullptr,
        bool saveFullToCache = false,
        const QString& cachePrefix = QString()
    );
    /**
     * @brief 从图像路径使用 Tesseract OCR 识别指定区域的项目。
     * @param identificationName 识别的名称。
     * @param rect 要识别的矩形区域。
     * @param ocrType OCR 类型，默认值为 "text"。
     * @param tessdata_path tessdata 的路径，默认为空字符串。
     * @param imagePath 图像的路径，默认为空 QString。
     * @return 返回识别结果的 QVariantMap。
     */
    static QVariantMap identify_item_from_imagepath(
        const QString& identificationName,
        const QRect& rect,
        const std::string& ocrType = std::string("text"),
        const std::string& tessdata_path = std::string(),
        const QString& imagePath = QString()
    );
};

#endif // TESSERACTOCR_H