/********************************************************************************
** Form generated from reading UI file 'CFormData.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMDATA_H
#define UI_CFORMDATA_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormDataClass
{
public:
    QTableWidget *tableWidget;
    QPushButton *pushButton;
    QWidget *widget;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_name;

    void setupUi(QWidget *CFormDataClass)
    {
        if (CFormDataClass->objectName().isEmpty())
            CFormDataClass->setObjectName(QString::fromUtf8("CFormDataClass"));
        CFormDataClass->resize(309, 793);
        tableWidget = new QTableWidget(CFormDataClass);
        tableWidget->setObjectName(QString::fromUtf8("tableWidget"));
        tableWidget->setGeometry(QRect(10, 50, 291, 681));
        pushButton = new QPushButton(CFormDataClass);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(50, 750, 75, 24));
        widget = new QWidget(CFormDataClass);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setGeometry(QRect(20, 20, 281, 24));
        horizontalLayout = new QHBoxLayout(widget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(widget);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_name = new QLineEdit(widget);
        lineEdit_name->setObjectName(QString::fromUtf8("lineEdit_name"));

        horizontalLayout->addWidget(lineEdit_name);


        retranslateUi(CFormDataClass);
        QObject::connect(pushButton, SIGNAL(clicked()), CFormDataClass, SLOT(slotDone()));

        QMetaObject::connectSlotsByName(CFormDataClass);
    } // setupUi

    void retranslateUi(QWidget *CFormDataClass)
    {
        CFormDataClass->setWindowTitle(QCoreApplication::translate("CFormDataClass", "CFormData", nullptr));
        pushButton->setText(QCoreApplication::translate("CFormDataClass", "\347\241\256\345\256\232", nullptr));
        label->setText(QCoreApplication::translate("CFormDataClass", "\346\225\260\346\215\256\345\272\223\345\220\215\347\247\260\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormDataClass: public Ui_CFormDataClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMDATA_H
