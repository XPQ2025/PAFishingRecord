//
// Created by XPQ on 2025/10/29.
//

#include "include/utils/DialogUtils.h"
#include <QMessageBox>
#include <QFileDialog>

void DialogUtils::showInformation(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::information(parent, title, text, QMessageBox::Ok);
}

void DialogUtils::showWarning(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::warning(parent, title, text, QMessageBox::Ok);
}

void DialogUtils::showCritical(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::critical(parent, title, text, QMessageBox::Ok);
}

bool DialogUtils::showConfirmation(QWidget* parent, const QString& title, const QString& text) {
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(parent, title, text, QMessageBox::Yes | QMessageBox::No);

    return (reply == QMessageBox::Yes);
}

QString DialogUtils::getOpenFileName(QWidget* parent, const QString& caption, const QString& dir, const QString& filter) {
    return QFileDialog::getOpenFileName(parent, caption, dir, filter);
}

QString DialogUtils::getSaveFileName(QWidget* parent, const QString& caption, const QString& dir, const QString& filter) {
    return QFileDialog::getSaveFileName(parent, caption, dir, filter);
}