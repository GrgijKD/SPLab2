#pragma once

#include <QtWidgets/QMainWindow>
#include "ui_SPLab2.h"

class SPLab2 : public QMainWindow
{
    Q_OBJECT

public:
    SPLab2(QWidget *parent = nullptr);
    ~SPLab2();

private:
    Ui::SPLab2Class ui;
};

