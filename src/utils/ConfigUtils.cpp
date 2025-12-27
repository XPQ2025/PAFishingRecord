//
// Created by XPQ on 2025/11/5.
//

#include "include/utils/ConfigUtils.h"

ConfigUtils::ConfigUtils(const QString& filePath) {
    settings = new QSettings(filePath, QSettings::IniFormat);
}

ConfigUtils::~ConfigUtils() {
    delete settings;
}

QRect ConfigUtils::getRect(const QString& group, const QString& key) {
    settings->beginGroup(group);
    int x = settings->value(key + "_x", 0).toInt();
    int y = settings->value(key + "_y", 0).toInt();
    int w = settings->value(key + "_w", 0).toInt();
    int h = settings->value(key + "_h", 0).toInt();
    settings->endGroup();
    return QRect(x, y, w, h);
}

QString ConfigUtils::getString(const QString& group, const QString& key, const QString& defaultValue) {
    settings->beginGroup(group);
    QString value = settings->value(key, defaultValue).toString();
    settings->endGroup();
    return value;
}

int ConfigUtils::getInt(const QString& group, const QString& key, int defaultValue) {
    settings->beginGroup(group);
    int value = settings->value(key, defaultValue).toInt();
    settings->endGroup();
    return value;
}

double ConfigUtils::getDouble(const QString& group, const QString& key, double defaultValue) {
    settings->beginGroup(group);
    double value = settings->value(key, defaultValue).toDouble();
    settings->endGroup();
    return value;
}