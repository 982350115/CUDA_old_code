/********************************************************************************
** Form generated from reading UI file 'CFormSetMachineNode.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSETMACHINENODE_H
#define UI_CFORMSETMACHINENODE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormSetMachineNodeClass
{
public:
    QGroupBox *groupBox_2;
    QGridLayout *gridLayout;
    QLabel *label_6;
    QLabel *label_7;
    QLabel *label_8;
    QLineEdit *lineEdit_X;
    QLineEdit *lineEdit_Y;
    QLineEdit *lineEdit_Z;
    QLabel *label_9;
    QLabel *label_10;
    QLabel *label_11;
    QLineEdit *lineEdit_Rx;
    QLineEdit *lineEdit_Ry;
    QLineEdit *lineEdit_Rz;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout_3;
    QLabel *label_4;
    QLabel *label_12;
    QLineEdit *lineEdit_X_Pos;
    QLineEdit *lineEdit_X_Neg;
    QLineEdit *lineEdit_X_Now;
    QLabel *label_5;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_NodeName;
    QPushButton *pushBt_Done;

    void setupUi(QWidget *CFormSetMachineNodeClass)
    {
        if (CFormSetMachineNodeClass->objectName().isEmpty())
            CFormSetMachineNodeClass->setObjectName(QString::fromUtf8("CFormSetMachineNodeClass"));
        CFormSetMachineNodeClass->resize(433, 446);
        groupBox_2 = new QGroupBox(CFormSetMachineNodeClass);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(10, 120, 411, 161));
        QSizePolicy sizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(groupBox_2->sizePolicy().hasHeightForWidth());
        groupBox_2->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(groupBox_2);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_6 = new QLabel(groupBox_2);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_6, 0, 0, 1, 1);

        label_7 = new QLabel(groupBox_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_7, 0, 1, 1, 1);

        label_8 = new QLabel(groupBox_2);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_8, 0, 2, 1, 1);

        lineEdit_X = new QLineEdit(groupBox_2);
        lineEdit_X->setObjectName(QString::fromUtf8("lineEdit_X"));

        gridLayout->addWidget(lineEdit_X, 1, 0, 1, 1);

        lineEdit_Y = new QLineEdit(groupBox_2);
        lineEdit_Y->setObjectName(QString::fromUtf8("lineEdit_Y"));

        gridLayout->addWidget(lineEdit_Y, 1, 1, 1, 1);

        lineEdit_Z = new QLineEdit(groupBox_2);
        lineEdit_Z->setObjectName(QString::fromUtf8("lineEdit_Z"));

        gridLayout->addWidget(lineEdit_Z, 1, 2, 1, 1);

        label_9 = new QLabel(groupBox_2);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_9, 2, 0, 1, 1);

        label_10 = new QLabel(groupBox_2);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_10, 2, 1, 1, 1);

        label_11 = new QLabel(groupBox_2);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label_11, 2, 2, 1, 1);

        lineEdit_Rx = new QLineEdit(groupBox_2);
        lineEdit_Rx->setObjectName(QString::fromUtf8("lineEdit_Rx"));

        gridLayout->addWidget(lineEdit_Rx, 3, 0, 1, 1);

        lineEdit_Ry = new QLineEdit(groupBox_2);
        lineEdit_Ry->setObjectName(QString::fromUtf8("lineEdit_Ry"));

        gridLayout->addWidget(lineEdit_Ry, 3, 1, 1, 1);

        lineEdit_Rz = new QLineEdit(groupBox_2);
        lineEdit_Rz->setObjectName(QString::fromUtf8("lineEdit_Rz"));

        gridLayout->addWidget(lineEdit_Rz, 3, 2, 1, 1);

        groupBox_3 = new QGroupBox(CFormSetMachineNodeClass);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        groupBox_3->setGeometry(QRect(10, 290, 411, 101));
        QSizePolicy sizePolicy1(QSizePolicy::Maximum, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(groupBox_3->sizePolicy().hasHeightForWidth());
        groupBox_3->setSizePolicy(sizePolicy1);
        gridLayout_3 = new QGridLayout(groupBox_3);
        gridLayout_3->setSpacing(6);
        gridLayout_3->setContentsMargins(11, 11, 11, 11);
        gridLayout_3->setObjectName(QString::fromUtf8("gridLayout_3"));
        label_4 = new QLabel(groupBox_3);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setAlignment(Qt::AlignCenter);

        gridLayout_3->addWidget(label_4, 0, 1, 1, 1);

        label_12 = new QLabel(groupBox_3);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setAlignment(Qt::AlignCenter);

        gridLayout_3->addWidget(label_12, 0, 0, 1, 1);

        lineEdit_X_Pos = new QLineEdit(groupBox_3);
        lineEdit_X_Pos->setObjectName(QString::fromUtf8("lineEdit_X_Pos"));

        gridLayout_3->addWidget(lineEdit_X_Pos, 1, 1, 1, 1);

        lineEdit_X_Neg = new QLineEdit(groupBox_3);
        lineEdit_X_Neg->setObjectName(QString::fromUtf8("lineEdit_X_Neg"));

        gridLayout_3->addWidget(lineEdit_X_Neg, 1, 2, 1, 1);

        lineEdit_X_Now = new QLineEdit(groupBox_3);
        lineEdit_X_Now->setObjectName(QString::fromUtf8("lineEdit_X_Now"));

        gridLayout_3->addWidget(lineEdit_X_Now, 1, 0, 1, 1);

        label_5 = new QLabel(groupBox_3);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setAlignment(Qt::AlignCenter);

        gridLayout_3->addWidget(label_5, 0, 2, 1, 1);

        groupBox = new QGroupBox(CFormSetMachineNodeClass);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(10, 20, 411, 91));
        sizePolicy.setHeightForWidth(groupBox->sizePolicy().hasHeightForWidth());
        groupBox->setSizePolicy(sizePolicy);
        horizontalLayout = new QHBoxLayout(groupBox);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(groupBox);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_NodeName = new QLineEdit(groupBox);
        lineEdit_NodeName->setObjectName(QString::fromUtf8("lineEdit_NodeName"));
        lineEdit_NodeName->setReadOnly(true);

        horizontalLayout->addWidget(lineEdit_NodeName);

        pushBt_Done = new QPushButton(CFormSetMachineNodeClass);
        pushBt_Done->setObjectName(QString::fromUtf8("pushBt_Done"));
        pushBt_Done->setGeometry(QRect(160, 400, 111, 31));

        retranslateUi(CFormSetMachineNodeClass);
        QObject::connect(pushBt_Done, SIGNAL(clicked()), CFormSetMachineNodeClass, SLOT(slotSetDone()));

        QMetaObject::connectSlotsByName(CFormSetMachineNodeClass);
    } // setupUi

    void retranslateUi(QWidget *CFormSetMachineNodeClass)
    {
        CFormSetMachineNodeClass->setWindowTitle(QCoreApplication::translate("CFormSetMachineNodeClass", "CFormSetMachineNode", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("CFormSetMachineNodeClass", "\345\257\274\345\205\245\346\250\241\345\236\213\345\235\220\346\240\207\347\263\273\344\270\213\357\274\214\346\263\225\345\205\260\345\244\204\347\233\270\345\257\271\344\270\212\344\270\200\344\270\252\351\203\250\344\273\266\345\235\220\346\240\207\347\263\273\347\232\204\344\275\215\345\247\277\345\205\263\347\263\273", nullptr));
        label_6->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "X", nullptr));
        label_7->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "Y", nullptr));
        label_8->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "Z", nullptr));
        label_9->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "Rx", nullptr));
        label_10->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "Ry", nullptr));
        label_11->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "Rz", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("CFormSetMachineNodeClass", "\350\275\264\344\275\215\347\275\256\344\277\241\346\201\257", nullptr));
        label_4->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "\346\255\243\351\231\220\344\275\215", nullptr));
        label_12->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "\345\275\223\345\211\215\350\275\264\344\275\215\347\275\256", nullptr));
        label_5->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "\350\264\237\351\231\220\344\275\215", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormSetMachineNodeClass", "\346\234\272\345\272\212\351\203\250\344\273\266\345\261\236\346\200\247", nullptr));
        label->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "\351\203\250\344\273\266\350\277\220\345\212\250\350\275\264\357\274\232", nullptr));
        pushBt_Done->setText(QCoreApplication::translate("CFormSetMachineNodeClass", "\345\256\214\346\210\220", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormSetMachineNodeClass: public Ui_CFormSetMachineNodeClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSETMACHINENODE_H
