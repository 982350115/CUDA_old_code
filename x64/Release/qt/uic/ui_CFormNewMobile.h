/********************************************************************************
** Form generated from reading UI file 'CFormNewMobile.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMNEWMOBILE_H
#define UI_CFORMNEWMOBILE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QScrollArea>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormNewMobileClass
{
public:
    QScrollArea *scrollArea_Bts;
    QWidget *scrollAreaWidgetContents;

    void setupUi(QWidget *CFormNewMobileClass)
    {
        if (CFormNewMobileClass->objectName().isEmpty())
            CFormNewMobileClass->setObjectName(QString::fromUtf8("CFormNewMobileClass"));
        CFormNewMobileClass->resize(600, 400);
        scrollArea_Bts = new QScrollArea(CFormNewMobileClass);
        scrollArea_Bts->setObjectName(QString::fromUtf8("scrollArea_Bts"));
        scrollArea_Bts->setGeometry(QRect(-1, -1, 601, 401));
        scrollArea_Bts->setMouseTracking(true);
        scrollArea_Bts->setTabletTracking(true);
        scrollArea_Bts->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
        scrollArea_Bts->setWidgetResizable(true);
        scrollAreaWidgetContents = new QWidget();
        scrollAreaWidgetContents->setObjectName(QString::fromUtf8("scrollAreaWidgetContents"));
        scrollAreaWidgetContents->setGeometry(QRect(0, 0, 582, 399));
        scrollArea_Bts->setWidget(scrollAreaWidgetContents);

        retranslateUi(CFormNewMobileClass);

        QMetaObject::connectSlotsByName(CFormNewMobileClass);
    } // setupUi

    void retranslateUi(QWidget *CFormNewMobileClass)
    {
        CFormNewMobileClass->setWindowTitle(QCoreApplication::translate("CFormNewMobileClass", "CFormNewMobile", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormNewMobileClass: public Ui_CFormNewMobileClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMNEWMOBILE_H
