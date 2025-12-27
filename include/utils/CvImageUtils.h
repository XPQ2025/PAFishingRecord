//
// Created by XPQ on 2025/11/2.
//

#pragma once

#include <QPixmap>
#include <QVariantMap>
#include <opencv2/core/mat.hpp>

class CvImageUtils {
public:
    /**
     * @brief 对指定区域执行模板匹配并识别物品/标签
     *
     * 使用给定的模板库（baseRel + labels）在 region 区域内执行模板匹配或其它相似度判断，
     * 返回包含识别结果的 QVariantMap（例如可能包含 status、text、raw、score、rect 等键，用以描述识别状态和细节）。
     *
     * @param itemType    识别项的类型或名称（用于日志/缓存/提示等）
     * @param region      在全图中要进行识别的矩形区域（坐标为窗口/图像坐标系）
     * @param baseRel     模板基础路径（相对路径或目录，用于在此目录下查找 labels 对应的模板文件）
     * @param labels      模板标签列表（每一项通常对应一个模板文件名或模板标识）
     * @param threshold   判定为匹配的阈值（相似度/分数阈值），高于该值视为匹配
     * @param fullPixmap  可选：完整截图或全图像素，用于在没有外部图像时进行裁切或绘制；若为 nullptr 则函数可能自行加载或使用其他来源
     * @param saveFullToCache 可选：是否将 fullPixmap 保存到缓存（用于调试或回放），默认 false
     * @param cachePrefix 可选：缓存文件名前缀，默认 "tmshot"
     * @return QVariantMap 包含识别结果与诊断信息的映射（键值结构依实现而定）
     */
    static QVariantMap identify_item(const QString& itemType,
                                     const QRect& region,
                                     const QString& baseRel,
                                     const QStringList& labels,
                                     double threshold,
                                     const QPixmap* fullPixmap = nullptr,
                                     bool saveFullToCache = false,
                                     const QString& cachePrefix = QString("tmshot"));

private:
    /**
     * @brief 从磁盘或路径加载图像为 OpenCV 的 cv::Mat
     *
     * 根据给定路径读取图像并转换为 cv::Mat 以便 OpenCV 后续处理。
     *
     * @param path  图像文件路径（绝对或相对）
     * @return cv::Mat 加载后的图像矩阵，若加载失败返回空的 cv::Mat
     */
    static cv::Mat loadImage(const QString &path);

    /**
     * @brief 将 Qt 的 QImage 转换为 OpenCV 的 cv::Mat
     *
     * 执行像素格式与内存布局的转换，使 Qt 图像可被 OpenCV 处理。
     *
     * @param image  输入的 QImage 引用
     * @return cv::Mat 转换得到的 OpenCV 矩阵
     */
    static cv::Mat QImageToCvMat(const QImage &image);

    /**
     * @brief 在给定的 ROI（roiMat）中，使用单个模板进行匹配并返回匹配信息
     *
     * 对 roiMat 与指定模板文件路径对应的模板图像执行匹配，计算匹配分数并确定匹配矩形。
     *
     * @param roiMat        要在其内查找模板的子图（OpenCV cv::Mat）
     * @param templatePath  模板图像的文件路径
     * @param outScore      输出参数：该次匹配得到的相似度/分数
     * @param outRect       输出参数：匹配在 roiMat（或对应坐标系）中的矩形位置
     * @return bool         若匹配成功（即计算完成并获得有效分数/矩形）返回 true；否则返回 false
     */
    static bool matchTemplateInRegion(const cv::Mat &roiMat,
                                      const QString &templatePath,
                                      double &outScore,
                                      QRect &outRect);
};
