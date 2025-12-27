//
// Created by XPQ on 2025/11/1.
//

#ifndef MODEL_WINDOWUTILS_H
#define MODEL_WINDOWUTILS_H


#include <QWidget>

class WindowUtils {
public:
    /**
     * @brief 将窗口置于顶层。
     * @param widget 目标窗口部件。
     */
    static void setWindowTopMost(QWidget *widget);

    /**
     * @brief 取消窗口的顶层状态。
     * @param widget 目标窗口部件。
     */
    static void cancelWindowTopMost(QWidget *widget);

    /**
     * @brief 将窗口移动到其所在屏幕的右上角。
     * @param widget 目标窗口部件。
     * @param xOffset X轴方向的偏移量。
     * @param yOffset Y轴方向的偏移量。
     */
    static void moveToTopRight(QWidget *widget, int xOffset = 0, int yOffset = 0);
};


#endif //MODEL_WINDOWUTILS_H