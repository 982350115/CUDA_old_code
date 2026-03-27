/********************************************************************************
** Form generated from reading UI file 'CFormGCoord.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMGCOORD_H
#define UI_CFORMGCOORD_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormGCoordClass
{
public:
    QTableWidget *tableWidget;
    QPushButton *pushButton;

    void setupUi(QWidget *CFormGCoordClass)
    {
        if (CFormGCoordClass->objectName().isEmpty())
            CFormGCoordClass->setObjectName(QString::fromUtf8("CFormGCoordClass"));
        CFormGCoordClass->resize(451, 580);
        tableWidget = new QTableWidget(CFormGCoordClass);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setGeometry(QRect(10, 10, 431, 491));
        pushButton = new QPushButton(CFormGCoordClass);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(180, 520, 101, 31));

        retranslateUi(CFormGCoordClass);
        QObject::connect(pushButton, SIGNAL(clicked()), CFormGCoordClass, SLOT(slotDone()));

        QMetaObject::connectSlotsByName(CFormGCoordClass);
    } // setupUi

    void retranslateUi(QWidget *CFormGCoordClass)
    {
        CFormGCoordClass->setWindowTitle(QCoreApplication::translate("CFormGCoordClass", "CFormGCoord", nullptr));
        pushButton->setText(QCoreApplication::translate("CFormGCoordClass", "OK", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormGCoordClass: public Ui_CFormGCoordClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMGCOORD_H
