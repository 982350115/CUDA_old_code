/********************************************************************************
** Form generated from reading UI file 'CDlgFileSet.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CDLGFILESET_H
#define UI_CDLGFILESET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>

QT_BEGIN_NAMESPACE

class Ui_CDlgFileSetClass
{
public:
    QGroupBox *groupBox;
    QTableWidget *tableWidget_Unstandard;
    QGroupBox *groupBox_2;
    QTableWidget *tableWidget_Standard;
    QGroupBox *groupBox_3;
    QLabel *label;
    QLabel *label_2;
    QPushButton *pushBt_OK;

    void setupUi(QDialog *CDlgFileSetClass)
    {
        if (CDlgFileSetClass->objectName().isEmpty())
            CDlgFileSetClass->setObjectName(QString::fromUtf8("CDlgFileSetClass"));
        CDlgFileSetClass->resize(916, 516);
        groupBox = new QGroupBox(CDlgFileSetClass);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(10, 10, 431, 341));
        tableWidget_Unstandard = new QTableWidget(groupBox);
        tableWidget_Unstandard->setObjectName(QString::fromUtf8("tableWidget_Unstandard"));
        tableWidget_Unstandard->setGeometry(QRect(10, 20, 411, 311));
        groupBox_2 = new QGroupBox(CDlgFileSetClass);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(470, 10, 431, 341));
        tableWidget_Standard = new QTableWidget(groupBox_2);
        tableWidget_Standard->setObjectName(QString::fromUtf8("tableWidget_Standard"));
        tableWidget_Standard->setGeometry(QRect(10, 20, 411, 311));
        groupBox_3 = new QGroupBox(CDlgFileSetClass);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        groupBox_3->setGeometry(QRect(10, 360, 891, 91));
        label = new QLabel(groupBox_3);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(50, 20, 771, 16));
        label_2 = new QLabel(groupBox_3);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(50, 50, 771, 16));
        pushBt_OK = new QPushButton(CDlgFileSetClass);
        pushBt_OK->setObjectName(QString::fromUtf8("pushBt_OK"));
        pushBt_OK->setGeometry(QRect(420, 460, 75, 24));

        retranslateUi(CDlgFileSetClass);

        QMetaObject::connectSlotsByName(CDlgFileSetClass);
    } // setupUi

    void retranslateUi(QDialog *CDlgFileSetClass)
    {
        CDlgFileSetClass->setWindowTitle(QCoreApplication::translate("CDlgFileSetClass", "CDlgFileSet", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CDlgFileSetClass", "G\344\273\243\347\240\201\344\270\255\347\232\204\351\235\236\346\240\207\346\214\207\344\273\244", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("CDlgFileSetClass", "\345\257\271\345\272\224\347\232\204\346\240\207\345\207\206G\344\273\243\347\240\201\346\214\207\344\273\244", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("CDlgFileSetClass", "\346\217\220\347\244\272\357\274\232", nullptr));
        label->setText(QCoreApplication::translate("CDlgFileSetClass", "\347\224\250\345\210\206\345\217\267\342\200\234;\342\200\235\351\232\224\345\274\200\345\205\263\351\224\256\350\257\215\357\274\214\344\276\213\345\246\202\357\274\232G\344\273\243\347\240\201\344\270\255\351\235\236\346\240\207\346\214\207\344\273\244\350\241\214\342\200\234G65 P9015 A90.000 C270.000\342\200\235 \351\234\200\350\246\201\346\233\277\346\215\242\346\210\220 \342\200\234G68.2 P1 Q123 X0 Y0 I0.0 J90.0 K270.0 \342\200\235", nullptr));
        label_2->setText(QCoreApplication::translate("CDlgFileSetClass", "\345\267\246\344\276\247\350\256\276\347\275\256\344\270\272\357\274\232G\344\273\243\347\240\201\344\270\255\351\235\236\346\240\207\346\214\207\344\273\244\350\241\214\342\200\234G65 P9015; A;C\342\200\235 ,\345\217\263\344\276\247\350\256\276\347\275\256\344\270\272\"G68.2 P1 Q123 X0 Y0; I;K\"", nullptr));
        pushBt_OK->setText(QCoreApplication::translate("CDlgFileSetClass", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CDlgFileSetClass: public Ui_CDlgFileSetClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CDLGFILESET_H
