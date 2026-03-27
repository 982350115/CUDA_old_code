/********************************************************************************
** Form generated from reading UI file 'CFormNewRobot.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMNEWROBOT_H
#define UI_CFORMNEWROBOT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormNewRobotClass
{
public:
    QScrollArea *scrollArea_Bts;
    QWidget *scrollAreaWidgetContents;

    void setupUi(QWidget *CFormNewRobotClass)
    {
        if (CFormNewRobotClass->objectName().isEmpty())
            CFormNewRobotClass->setObjectName(QString::fromUtf8("CFormNewRobotClass"));
        CFormNewRobotClass->resize(601, 400);
        scrollArea_Bts = new QScrollArea(CFormNewRobotClass);
        scrollArea_Bts->setObjectName(QString::fromUtf8("scrollArea_Bts"));
        scrollArea_Bts->setGeometry(QRect(0, 0, 601, 401));
        scrollArea_Bts->setMouseTracking(true);
        scrollArea_Bts->setTabletTracking(true);
        scrollArea_Bts->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        scrollArea_Bts->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 582, 399));
        scrollArea_Bts->setWidget(scrollAreaWidgetContents);

        retranslateUi(CFormNewRobotClass);

        QMetaObject::connectSlotsByName(CFormNewRobotClass);
    } // setupUi

    void retranslateUi(QWidget *CFormNewRobotClass)
    {
        CFormNewRobotClass->setWindowTitle(QCoreApplication::translate("CFormNewRobotClass", "CFormNewRobot", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormNewRobotClass: public Ui_CFormNewRobotClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMNEWROBOT_H
