/********************************************************************************
** Form generated from reading UI file 'CFormShowWarning.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSHOWWARNING_H
#define UI_CFORMSHOWWARNING_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormShowWarningClass
{
public:
    QTableWidget *tableWidget_Warning;

    void setupUi(QWidget *CFormShowWarningClass)
    {
        if (CFormShowWarningClass->objectName().isEmpty())
            CFormShowWarningClass->setObjectName(QString::fromUtf8("CFormShowWarningClass"));
        CFormShowWarningClass->resize(1858, 169);
        tableWidget_Warning = new QTableWidget(CFormShowWarningClass);
        tableWidget_Warning->setObjectName(QString::fromUtf8("tableWidget_Warning"));
        tableWidget_Warning->setGeometry(QRect(0, 0, 1861, 171));

        retranslateUi(CFormShowWarningClass);

        QMetaObject::connectSlotsByName(CFormShowWarningClass);
    } // setupUi

    void retranslateUi(QWidget *CFormShowWarningClass)
    {
        CFormShowWarningClass->setWindowTitle(QCoreApplication::translate("CFormShowWarningClass", "CFormShowWarning", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormShowWarningClass: public Ui_CFormShowWarningClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSHOWWARNING_H
