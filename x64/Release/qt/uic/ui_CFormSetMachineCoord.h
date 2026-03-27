/********************************************************************************
** Form generated from reading UI file 'CFormSetMachineCoord.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSETMACHINECOORD_H
#define UI_CFORMSETMACHINECOORD_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormSetMachineCoordClass
{
public:
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label;
    QLabel *label_2;
    QLabel *label_3;
    QLineEdit *lineEdit_X;
    QLineEdit *lineEdit_Y;
    QLineEdit *lineEdit_Z;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_4;
    QLineEdit *lineEdit_RX;
    QLineEdit *lineEdit_RY;
    QLineEdit *lineEdit_RZ;
    QPushButton *pushBt_OK;
    QPushButton *pushBt_CANCEL;

    void setupUi(QWidget *CFormSetMachineCoordClass)
    {
        if (CFormSetMachineCoordClass->objectName().isEmpty())
            CFormSetMachineCoordClass->setObjectName(QString::fromUtf8("CFormSetMachineCoordClass"));
        CFormSetMachineCoordClass->resize(462, 251);
        groupBox = new QGroupBox(CFormSetMachineCoordClass);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(10, 10, 431, 127));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_2, 0, 1, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_3, 0, 2, 1, 1);

        lineEdit_X = new QLineEdit(groupBox);
        lineEdit_X->setObjectName(QString::fromUtf8("lineEdit_X"));

        gridLayout->addWidget(lineEdit_X, 1, 0, 1, 1);

        lineEdit_Y = new QLineEdit(groupBox);
        lineEdit_Y->setObjectName(QString::fromUtf8("lineEdit_Y"));

        gridLayout->addWidget(lineEdit_Y, 1, 1, 1, 1);

        lineEdit_Z = new QLineEdit(groupBox);
        lineEdit_Z->setObjectName(QString::fromUtf8("lineEdit_Z"));

        gridLayout->addWidget(lineEdit_Z, 1, 2, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_5, 2, 0, 1, 1);

        label_6 = new QLabel(groupBox);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_6, 2, 1, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_4, 2, 2, 1, 1);

        lineEdit_RX = new QLineEdit(groupBox);
        lineEdit_RX->setObjectName(QString::fromUtf8("lineEdit_RX"));

        gridLayout->addWidget(lineEdit_RX, 3, 0, 1, 1);

        lineEdit_RY = new QLineEdit(groupBox);
        lineEdit_RY->setObjectName(QString::fromUtf8("lineEdit_RY"));

        gridLayout->addWidget(lineEdit_RY, 3, 1, 1, 1);

        lineEdit_RZ = new QLineEdit(groupBox);
        lineEdit_RZ->setObjectName(QString::fromUtf8("lineEdit_RZ"));

        gridLayout->addWidget(lineEdit_RZ, 3, 2, 1, 1);

        pushBt_OK = new QPushButton(CFormSetMachineCoordClass);
        pushBt_OK->setObjectName(QString::fromUtf8("pushBt_OK"));
        pushBt_OK->setGeometry(QRect(80, 190, 101, 31));
        pushBt_CANCEL = new QPushButton(CFormSetMachineCoordClass);
        pushBt_CANCEL->setObjectName(QString::fromUtf8("pushBt_CANCEL"));
        pushBt_CANCEL->setGeometry(QRect(260, 190, 101, 31));

        retranslateUi(CFormSetMachineCoordClass);
        QObject::connect(pushBt_OK, SIGNAL(clicked()), CFormSetMachineCoordClass, SLOT(slot_Done()));
        QObject::connect(pushBt_CANCEL, SIGNAL(clicked()), CFormSetMachineCoordClass, SLOT(slot_Cancel()));

        QMetaObject::connectSlotsByName(CFormSetMachineCoordClass);
    } // setupUi

    void retranslateUi(QWidget *CFormSetMachineCoordClass)
    {
        CFormSetMachineCoordClass->setWindowTitle(QCoreApplication::translate("CFormSetMachineCoordClass", "CFormSetMachineCoord", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormSetMachineCoordClass", "\346\234\272\345\272\212\345\235\220\346\240\207\347\263\273 \347\233\270\345\257\271 \346\250\241\345\236\213\345\235\220\346\240\207\347\263\273 \347\232\204\345\217\230\346\215\242", nullptr));
        label->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "X", nullptr));
        label_2->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "Y", nullptr));
        label_3->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "Z", nullptr));
        label_5->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "RX", nullptr));
        label_6->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "RY", nullptr));
        label_4->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "RZ", nullptr));
        pushBt_OK->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "OK", nullptr));
        pushBt_CANCEL->setText(QCoreApplication::translate("CFormSetMachineCoordClass", "Cancel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormSetMachineCoordClass: public Ui_CFormSetMachineCoordClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSETMACHINECOORD_H
