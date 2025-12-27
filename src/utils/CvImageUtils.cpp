//
// Created by XPQ on 2025/11/2.
//

#include "include/utils/CvImageUtils.h"
#include "include/utils/ImageUtils.h"

#include <opencv2/opencv.hpp>
#include <opencv2/imgcodecs.hpp>
#include <QScreen>
#include <QDebug>
#include <QImage>
#include <QDir>

QVariantMap CvImageUtils::identify_item(const QString& itemType,
                                        const QRect& region,
                                        const QString& baseRel,
                                        const QStringList& labels,
                                        double threshold,
                                        const QPixmap* fullPixmap,
                                        bool saveFullToCache,
                                        const QString& cachePrefix)
{
    QVariantMap out;
    out["itemType"] = itemType;
    out["rect"] = QVariant::fromValue(region);

    try {
        if (region.width() <= 0 || region.height() <= 0) {
            out["status"] = "error";
            out["error"] = "invalid_region";
            return out;
        }

        QPixmap localFull;
        const QPixmap* usePixmap = fullPixmap;
        if (!usePixmap) {
            localFull = ImageUtils::captureFullScreenPixmap();
            usePixmap = &localFull;
            if (saveFullToCache && !localFull.isNull()) {
                QString saved = ImageUtils::savePixmapToCache(localFull, cachePrefix);
                if (!saved.isEmpty()) out["cached_fullpath"] = saved;
            }
        }

        if (!usePixmap || usePixmap->isNull()) {
            out["status"] = "error";
            out["error"] = "empty_pixmap";
            return out;
        }

        // 裁剪到 region 并转 cv::Mat
        QImage qimg = usePixmap->toImage().copy(region);
        cv::Mat roiMat = QImageToCvMat(qimg);
        if (roiMat.empty()) {
            out["status"] = "error";
            out["error"] = "failed_to_convert_region";
            return out;
        }

        // 遍历模板找最佳
        double bestScore = -DBL_MAX;
        QString bestLabel;
        QRect bestRect;
        QString appDir = QCoreApplication::applicationDirPath();

        for (const QString &label : labels) {
            QString filename = label + ".png";
            QString resPath = QString(":/") + baseRel + filename;
            QString fsPath = QDir(appDir).filePath(baseRel + filename);
            QString chosenPath;
            if (QFile::exists(resPath)) chosenPath = resPath;
            else if (QFile::exists(fsPath)) chosenPath = fsPath;
            else {
                QString alt = QDir::current().filePath(baseRel + filename);
                if (QFile::exists(alt)) chosenPath = alt;
            }
            if (chosenPath.isEmpty()) {
                qDebug() << "Template not found for" << label;
                continue;
            }

            double matchScore = -DBL_MAX;
            QRect matchRect;
            bool ok = matchTemplateInRegion(roiMat, chosenPath, matchScore, matchRect);
            qDebug() << "Template" << label << "score =" << matchScore << "path =" << chosenPath;
            if (matchScore > bestScore) {
                bestScore = matchScore;
                bestLabel = label;
                bestRect = matchRect;
            }
        }

        out["score"] = bestScore;
        out["bestRect"] = QVariant::fromValue(bestRect);

        if (bestLabel.isEmpty() || bestScore < threshold) {
            out["status"] = "not_found";
            out["label"] = QString();
            out["error"] = QString();
        } else {
            out["status"] = "ok";
            out["label"] = bestLabel;
            out["error"] = QString();
        }

    } catch (const std::exception &e) {
        out["status"] = "error";
        out["error"] = QString::fromUtf8(e.what());
    } catch (...) {
        out["status"] = "error";
        out["error"] = QString("unknown_exception");
    }

    return out;
}

cv::Mat CvImageUtils::loadImage(const QString &path) {
    if (path.startsWith(":/")) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) return cv::Mat();
        QByteArray ba = file.readAll();
        file.close();
        std::vector<uchar> vec(ba.begin(), ba.end());
        return cv::imdecode(vec, cv::IMREAD_COLOR);
    } else {
        return cv::imread(path.toStdString(), cv::IMREAD_COLOR);
    }
}

cv::Mat CvImageUtils::QImageToCvMat(const QImage &image) {
    QImage img = image.convertToFormat(QImage::Format_RGBA8888);
    cv::Mat mat(img.height(), img.width(), CV_8UC4, (void*)img.constBits(), img.bytesPerLine());
    cv::Mat matBGR;
    cv::cvtColor(mat, matBGR, cv::COLOR_RGBA2BGR);
    return matBGR.clone();
}

bool CvImageUtils::matchTemplateInRegion(const cv::Mat &roiMat,
                                         const QString &templatePath,
                                         double &outScore,
                                         QRect &outRect)
{
    outScore = -DBL_MAX;
    outRect = QRect();

    cv::Mat templ = loadImage(templatePath);
    if (templ.empty()) return false;
    if (templ.cols > roiMat.cols || templ.rows > roiMat.rows) return false;

    cv::Mat result;
    int result_cols = roiMat.cols - templ.cols + 1;
    int result_rows = roiMat.rows - templ.rows + 1;
    result.create(result_rows, result_cols, CV_32FC1);

    cv::matchTemplate(roiMat, templ, result, cv::TM_CCOEFF_NORMED);
    double minVal, maxVal;
    cv::Point minLoc, maxLoc;
    cv::minMaxLoc(result, &minVal, &maxVal, &minLoc, &maxLoc);

    outScore = maxVal;

    outRect = QRect(/* caller will adjust later: */ 0, 0, templ.cols, templ.rows);
    return true;
}
