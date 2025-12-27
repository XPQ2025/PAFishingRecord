//
// Created by XPQ on 2025/11/2.
//

#ifndef SCREENTOOL_H
#define SCREENTOOL_H

#include <QWidget>

class ScreenUtils {
public:
    /**
     * @brief 打印指定窗口所在屏幕的详细信息。
     * @param widget 目标窗口部件，如果为nullptr，则使用主屏幕。
     */
    static void printScreenInfo(QWidget *widget = nullptr);

    /**
     * @brief 获取并打印所有屏幕的逻辑和物理分辨率信息。
     */
    static void printAllScreenResolutions();
};

#endif // SCREENTOOL_H