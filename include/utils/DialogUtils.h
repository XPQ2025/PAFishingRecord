//
// Created by XPQ on 2025/10/29.
//

#ifndef DIALOGUTILS_H
#define DIALOGUTILS_H

#include <QString>

class QWidget;

/**
 * @brief 对话框工具类
 *
 * 封装了项目中常用的 Qt 对话框，例如消息框和文件对话框。
 * 所有方法均为静态方法，方便直接通过类名调用。
 */
class DialogUtils {
public:
    // 禁止创建此类的实例，因为它只包含静态成员
    DialogUtils() = delete;

    /**
     * @brief 显示一个信息提示框 (Information)
     * @param parent 父窗口指针，对话框会居中于父窗口
     * @param title 对话框标题
     * @param text  对话框显示的主要内容
     */
    static void showInformation(QWidget* parent, const QString& title, const QString& text);

    /**
     * @brief 显示一个警告提示框 (Warning)
     * @param parent 父窗口指针
     * @param title 标题
     * @param text  内容
     */
    static void showWarning(QWidget* parent, const QString& title, const QString& text);

    /**
     * @brief 显示一个严重错误提示框 (Critical)
     * @param parent 父窗口指针
     * @param title 标题
     * @param text 内容
     */
    static void showCritical(QWidget* parent, const QString& title, const QString& text);

    /**
     * @brief 显示一个确认对话框 (Question)，通常有 "是" 和 "否" 两个按钮
     * @param parent 父窗口指针
     * @param title 标题
     * @param text  问题文本
     * @return 如果用户点击 "是" (Yes) 则返回 true，否则返回 false
     */
    static bool showConfirmation(QWidget* parent, const QString& title, const QString& text);

    /**
     * @brief 调用“打开文件”对话框，让用户选择一个文件
     * @param parent 父窗口指针
     * @param caption 对话框的标题
     * @param dir 默认打开的目录
     * @param filter 文件类型过滤器，例如 "Images (*.png *.xpm *.jpg);;Text files (*.txt)"
     * @return 用户选择的文件的完整路径。如果用户取消了选择，则返回一个空 QString
     */
    static QString getOpenFileName(QWidget* parent,
                                   const QString& caption = "打开文件",
                                   const QString& dir = ".",
                                   const QString& filter = "所有文件 (*.*)");

    /**
     * @brief 调用“保存文件”对话框，让用户选择或输入一个文件名
     * @param parent 父窗口指针
     * @param caption 对话框的标题
     * @param dir 默认打开的目录
     * @param filter 文件类型过滤器
     * @return 用户指定的文件的完整路径。如果用户取消了操作，则返回一个空 QString
     */
    static QString getSaveFileName(QWidget* parent,
                                   const QString& caption = "保存文件",
                                   const QString& dir = ".",
                                   const QString& filter = "所有文件 (*.*)");
};

#endif //DIALOGUTILS_H