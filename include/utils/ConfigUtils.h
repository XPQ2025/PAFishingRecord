//
// Created by XPQ on 2025/11/5.
//

#ifndef CONFIGREADER_H
#define CONFIGREADER_H

#include <QSettings>
#include <QRect>
#include <QString>

/**
 * @brief 配置读取工具类
 *
 * 封装了对 INI 配置文件的读取操作，基于 QSettings 实现。
 * 构造时可指定配置文件路径，内部持有一个 QSettings 指针用于访问配置项。
 */
class ConfigUtils {
public:
    /**
     * @brief 构造函数，初始化 QSettings 并加载指定路径的配置文件
     *
     * @param filePath 配置文件路径，默认 "./resource/config.ini"
     */
    ConfigUtils(const QString& filePath = "./resource/config.ini");

    /**
     * @brief 析构函数，负责释放内部的 QSettings 资源
     */
    ~ConfigUtils();

    /**
     * @brief 从指定分组中读取 QRect 值
     *
     * 期望配置项以能够被转换为 QRect 的格式保存（例如 "x,y,width,height" 或 QSettings 支持的 QVariant 可直接转换的格式）。
     *
     * @param group 要读取的分组（INI 中的节名）
     * @param key   分组下的键名
     * @return QRect 读取到的矩形值；若未找到或格式不正确，返回一个默认的 QRect（实现依具体行为而定）
     */
    QRect getRect(const QString& group, const QString& key);

    /**
     * @brief 从指定分组中读取字符串值
     *
     * @param group        要读取的分组（INI 中的节名）
     * @param key          分组下的键名
     * @param defaultValue 当键不存在时返回的默认字符串，默认空字符串
     * @return QString     读取到的字符串或默认值
     */
    QString getString(const QString& group, const QString& key, const QString& defaultValue = "");

    /**
     * @brief 从指定分组中读取整数值
     *
     * @param group        要读取的分组（INI 中的节名）
     * @param key          分组下的键名
     * @param defaultValue 当键不存在或无法转换为整数时返回的默认值，默认 0
     * @return int         读取到的整数或默认值
     */
    int getInt(const QString& group, const QString& key, int defaultValue = 0);

    /**
     * @brief 从指定分组中读取浮点值
     *
     * @param group        要读取的分组（INI 中的节名）
     * @param key          分组下的键名
     * @param defaultValue 当键不存在或无法转换为浮点数时返回的默认值，默认 0.0
     * @return double      读取到的浮点值或默认值
     */
    double getDouble(const QString& group, const QString& key, double defaultValue = 0.0);

private:
    /**
     * @brief 内部 QSettings 指针，用于访问和读取配置文件
     *
     * ConfigUtils 对该指针负责（在构造时创建，在析构时释放）。
     */
    QSettings* settings;
};

#endif // CONFIGREADER_H
