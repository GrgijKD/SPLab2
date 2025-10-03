/********************************************************************************
** Form generated from reading UI file 'SPLab2.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_SPLAB2_H
#define UI_SPLAB2_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_SPLab2Class
{
public:
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QWidget *centralWidget;
    QStatusBar *statusBar;

    void setupUi(QMainWindow *SPLab2Class)
    {
        if (SPLab2Class->objectName().isEmpty())
            SPLab2Class->setObjectName("SPLab2Class");
        SPLab2Class->resize(600, 400);
        menuBar = new QMenuBar(SPLab2Class);
        menuBar->setObjectName("menuBar");
        SPLab2Class->setMenuBar(menuBar);
        mainToolBar = new QToolBar(SPLab2Class);
        mainToolBar->setObjectName("mainToolBar");
        SPLab2Class->addToolBar(mainToolBar);
        centralWidget = new QWidget(SPLab2Class);
        centralWidget->setObjectName("centralWidget");
        SPLab2Class->setCentralWidget(centralWidget);
        statusBar = new QStatusBar(SPLab2Class);
        statusBar->setObjectName("statusBar");
        SPLab2Class->setStatusBar(statusBar);

        retranslateUi(SPLab2Class);

        QMetaObject::connectSlotsByName(SPLab2Class);
    } // setupUi

    void retranslateUi(QMainWindow *SPLab2Class)
    {
        SPLab2Class->setWindowTitle(QCoreApplication::translate("SPLab2Class", "SPLab2", nullptr));
    } // retranslateUi

};

namespace Ui {
    class SPLab2Class: public Ui_SPLab2Class {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_SPLAB2_H
