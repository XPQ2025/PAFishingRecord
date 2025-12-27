//
// Created by XPQ on 2025/11/7.
//

#ifndef MODEL_HELPWINDOW_H
#define MODEL_HELPWINDOW_H

#include <QDialog>


QT_BEGIN_NAMESPACE

namespace Ui
{
    class HelpWindow;
}

QT_END_NAMESPACE

class HelpWindow : public QDialog
{
    Q_OBJECT

public:
    explicit HelpWindow(QWidget* parent = nullptr);
    ~HelpWindow() override;
    void initCustomComponents();
    void updateTbInformation();
    void updateLwInformation();

private:
    Ui::HelpWindow* ui;
};


#endif //MODEL_HELPWINDOW_H