/********************************************************************************
** Form generated from reading UI file 'CFormRename.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMRENAME_H
#define UI_CFORMRENAME_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormRenameClass
{
public:
    QLineEdit *lineEdit_name;
    QLabel *label;
    QPushButton *pushBt_rename_Ok;

    void setupUi(QWidget *CFormRenameClass)
    {
        if (CFormRenameClass->objectName().isEmpty())
            CFormRenameClass->setObjectName(QString::fromUtf8("CFormRenameClass"));
        CFormRenameClass->resize(221, 106);
        lineEdit_name = new QLineEdit(CFormRenameClass);
        lineEdit_name->setObjectName(QString::fromUtf8("lineEdit_name"));
        lineEdit_name->setGeometry(QRect(40, 40, 141, 21));
        label = new QLabel(CFormRenameClass);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 10, 53, 16));
        pushBt_rename_Ok = new QPushButton(CFormRenameClass);
        pushBt_rename_Ok->setObjectName(QString::fromUtf8("pushBt_rename_Ok"));
        pushBt_rename_Ok->setGeometry(QRect(70, 70, 75, 24));

        retranslateUi(CFormRenameClass);
        QObject::connect(pushBt_rename_Ok, SIGNAL(clicked()), CFormRenameClass, SLOT(slotRenameOK()));

        QMetaObject::connectSlotsByName(CFormRenameClass);
    } // setupUi

    void retranslateUi(QWidget *CFormRenameClass)
    {
        CFormRenameClass->setWindowTitle(QCoreApplication::translate("CFormRenameClass", "CFormRename", nullptr));
        label->setText(QCoreApplication::translate("CFormRenameClass", "\351\207\215\345\221\275\345\220\215\344\270\272\357\274\232", nullptr));
        pushBt_rename_Ok->setText(QCoreApplication::translate("CFormRenameClass", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormRenameClass: public Ui_CFormRenameClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMRENAME_H
