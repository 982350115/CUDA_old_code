/********************************************************************************
** Form generated from reading UI file 'CFormSetFix.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSETFIX_H
#define UI_CFORMSETFIX_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormSetFixClass
{
public:
    QGroupBox *groupBox;
    QLineEdit *lineEdit_RY1;
    QLineEdit *lineEdit_RZ1;
    QLineEdit *lineEdit_Z1;
    QLineEdit *lineEdit_RX1;
    QLineEdit *lineEdit_Y1;
    QLineEdit *lineEdit_X1;
    QLabel *label_2;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_6;
    QLabel *label_7;
    QGroupBox *groupBox_2;
    QLineEdit *lineEdit_RY2;
    QLineEdit *lineEdit_RZ2;
    QLineEdit *lineEdit_Z2;
    QLineEdit *lineEdit_RX2;
    QLineEdit *lineEdit_Y2;
    QLineEdit *lineEdit_X2;
    QLabel *label_8;
    QLabel *label_9;
    QLabel *label_10;
    QLabel *label_11;
    QLabel *label_12;
    QLabel *label_13;
    QPushButton *pushButton;
    QWidget *layoutWidget;
    QGridLayout *gridLayout;
    QPushButton *pushBt_InputModel;
    QLineEdit *lineEdit_Address;
    QLabel *label;
    QLineEdit *lineEdit_NodeName;

    void setupUi(QWidget *CFormSetFixClass)
    {
        if (CFormSetFixClass->objectName().isEmpty())
            CFormSetFixClass->setObjectName(QString::fromUtf8("CFormSetFixClass"));
        CFormSetFixClass->resize(436, 359);
        groupBox = new QGroupBox(CFormSetFixClass);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(20, 90, 401, 91));
        lineEdit_RY1 = new QLineEdit(groupBox);
        lineEdit_RY1->setObjectName(QString::fromUtf8("lineEdit_RY1"));
        lineEdit_RY1->setGeometry(QRect(260, 50, 61, 21));
        QPalette palette;
        QBrush brush(QColor(170, 255, 255, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Base, brush);
        QBrush brush1(QColor(255, 255, 255, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        QBrush brush2(QColor(240, 240, 240, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_RY1->setPalette(palette);
        lineEdit_RZ1 = new QLineEdit(groupBox);
        lineEdit_RZ1->setObjectName(QString::fromUtf8("lineEdit_RZ1"));
        lineEdit_RZ1->setGeometry(QRect(320, 50, 61, 21));
        QPalette palette1;
        QBrush brush3(QColor(170, 170, 255, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_RZ1->setPalette(palette1);
        lineEdit_Z1 = new QLineEdit(groupBox);
        lineEdit_Z1->setObjectName(QString::fromUtf8("lineEdit_Z1"));
        lineEdit_Z1->setGeometry(QRect(140, 50, 61, 21));
        QPalette palette2;
        QBrush brush4(QColor(255, 255, 0, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Z1->setPalette(palette2);
        lineEdit_RX1 = new QLineEdit(groupBox);
        lineEdit_RX1->setObjectName(QString::fromUtf8("lineEdit_RX1"));
        lineEdit_RX1->setGeometry(QRect(200, 50, 61, 21));
        QPalette palette3;
        QBrush brush5(QColor(170, 255, 0, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette3.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_RX1->setPalette(palette3);
        lineEdit_Y1 = new QLineEdit(groupBox);
        lineEdit_Y1->setObjectName(QString::fromUtf8("lineEdit_Y1"));
        lineEdit_Y1->setGeometry(QRect(80, 50, 61, 21));
        QPalette palette4;
        QBrush brush6(QColor(255, 170, 127, 255));
        brush6.setStyle(Qt::SolidPattern);
        palette4.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette4.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Y1->setPalette(palette4);
        lineEdit_X1 = new QLineEdit(groupBox);
        lineEdit_X1->setObjectName(QString::fromUtf8("lineEdit_X1"));
        lineEdit_X1->setGeometry(QRect(20, 50, 61, 21));
        QPalette palette5;
        QBrush brush7(QColor(255, 85, 127, 255));
        brush7.setStyle(Qt::SolidPattern);
        palette5.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette5.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_X1->setPalette(palette5);
        lineEdit_X1->setAutoFillBackground(false);
        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(30, 30, 41, 16));
        label_2->setAlignment(Qt::AlignCenter);
        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setGeometry(QRect(90, 30, 41, 16));
        label_3->setAlignment(Qt::AlignCenter);
        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(150, 30, 41, 16));
        label_4->setAlignment(Qt::AlignCenter);
        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(210, 30, 41, 16));
        label_5->setAlignment(Qt::AlignCenter);
        label_6 = new QLabel(groupBox);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setGeometry(QRect(270, 30, 41, 16));
        label_6->setAlignment(Qt::AlignCenter);
        label_7 = new QLabel(groupBox);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setGeometry(QRect(330, 30, 41, 16));
        label_7->setAlignment(Qt::AlignCenter);
        groupBox_2 = new QGroupBox(CFormSetFixClass);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(20, 200, 401, 91));
        lineEdit_RY2 = new QLineEdit(groupBox_2);
        lineEdit_RY2->setObjectName(QString::fromUtf8("lineEdit_RY2"));
        lineEdit_RY2->setGeometry(QRect(260, 50, 61, 21));
        QPalette palette6;
        palette6.setBrush(QPalette::Active, QPalette::Base, brush);
        palette6.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette6.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_RY2->setPalette(palette6);
        lineEdit_RZ2 = new QLineEdit(groupBox_2);
        lineEdit_RZ2->setObjectName(QString::fromUtf8("lineEdit_RZ2"));
        lineEdit_RZ2->setGeometry(QRect(320, 50, 61, 21));
        QPalette palette7;
        palette7.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette7.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette7.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_RZ2->setPalette(palette7);
        lineEdit_Z2 = new QLineEdit(groupBox_2);
        lineEdit_Z2->setObjectName(QString::fromUtf8("lineEdit_Z2"));
        lineEdit_Z2->setGeometry(QRect(140, 50, 61, 21));
        QPalette palette8;
        palette8.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette8.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette8.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Z2->setPalette(palette8);
        lineEdit_RX2 = new QLineEdit(groupBox_2);
        lineEdit_RX2->setObjectName(QString::fromUtf8("lineEdit_RX2"));
        lineEdit_RX2->setGeometry(QRect(200, 50, 61, 21));
        QPalette palette9;
        palette9.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette9.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette9.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_RX2->setPalette(palette9);
        lineEdit_Y2 = new QLineEdit(groupBox_2);
        lineEdit_Y2->setObjectName(QString::fromUtf8("lineEdit_Y2"));
        lineEdit_Y2->setGeometry(QRect(80, 50, 61, 21));
        QPalette palette10;
        palette10.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette10.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette10.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Y2->setPalette(palette10);
        lineEdit_X2 = new QLineEdit(groupBox_2);
        lineEdit_X2->setObjectName(QString::fromUtf8("lineEdit_X2"));
        lineEdit_X2->setGeometry(QRect(20, 50, 61, 21));
        QPalette palette11;
        palette11.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette11.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette11.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_X2->setPalette(palette11);
        lineEdit_X2->setAutoFillBackground(false);
        label_8 = new QLabel(groupBox_2);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(30, 30, 41, 16));
        label_8->setAlignment(Qt::AlignCenter);
        label_9 = new QLabel(groupBox_2);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(90, 30, 41, 16));
        label_9->setAlignment(Qt::AlignCenter);
        label_10 = new QLabel(groupBox_2);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(150, 30, 41, 16));
        label_10->setAlignment(Qt::AlignCenter);
        label_11 = new QLabel(groupBox_2);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(210, 30, 41, 16));
        label_11->setAlignment(Qt::AlignCenter);
        label_12 = new QLabel(groupBox_2);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(270, 30, 41, 16));
        label_12->setAlignment(Qt::AlignCenter);
        label_13 = new QLabel(groupBox_2);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(330, 30, 41, 16));
        label_13->setAlignment(Qt::AlignCenter);
        pushButton = new QPushButton(CFormSetFixClass);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(170, 310, 91, 31));
        layoutWidget = new QWidget(CFormSetFixClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(21, 20, 401, 53));
        gridLayout = new QGridLayout(layoutWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        pushBt_InputModel = new QPushButton(layoutWidget);
        pushBt_InputModel->setObjectName(QString::fromUtf8("pushBt_InputModel"));

        gridLayout->addWidget(pushBt_InputModel, 0, 0, 1, 1);

        lineEdit_Address = new QLineEdit(layoutWidget);
        lineEdit_Address->setObjectName(QString::fromUtf8("lineEdit_Address"));

        gridLayout->addWidget(lineEdit_Address, 0, 1, 1, 1);

        label = new QLabel(layoutWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(label, 1, 0, 1, 1);

        lineEdit_NodeName = new QLineEdit(layoutWidget);
        lineEdit_NodeName->setObjectName(QString::fromUtf8("lineEdit_NodeName"));

        gridLayout->addWidget(lineEdit_NodeName, 1, 1, 1, 1);


        retranslateUi(CFormSetFixClass);
        QObject::connect(pushBt_InputModel, SIGNAL(clicked()), CFormSetFixClass, SLOT(slotInputModel()));
        QObject::connect(pushButton, SIGNAL(clicked()), CFormSetFixClass, SLOT(slotSetDone()));

        QMetaObject::connectSlotsByName(CFormSetFixClass);
    } // setupUi

    void retranslateUi(QWidget *CFormSetFixClass)
    {
        CFormSetFixClass->setWindowTitle(QCoreApplication::translate("CFormSetFixClass", "CFormSetFix", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormSetFixClass", "\351\233\266\344\273\266\345\235\220\346\240\207\347\263\273\347\233\270\345\257\271\344\270\212\344\270\252\345\235\220\346\240\207\347\263\273\345\201\217\347\247\273", nullptr));
        label_2->setText(QCoreApplication::translate("CFormSetFixClass", "X", nullptr));
        label_3->setText(QCoreApplication::translate("CFormSetFixClass", "Y", nullptr));
        label_4->setText(QCoreApplication::translate("CFormSetFixClass", "Z", nullptr));
        label_5->setText(QCoreApplication::translate("CFormSetFixClass", "RX", nullptr));
        label_6->setText(QCoreApplication::translate("CFormSetFixClass", "RY", nullptr));
        label_7->setText(QCoreApplication::translate("CFormSetFixClass", "RZ", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("CFormSetFixClass", "\346\263\225\345\205\260\347\233\270\345\257\271\344\272\216\350\257\245\345\235\220\346\240\207\347\263\273\344\275\215\345\247\277", nullptr));
        label_8->setText(QCoreApplication::translate("CFormSetFixClass", "X", nullptr));
        label_9->setText(QCoreApplication::translate("CFormSetFixClass", "Y", nullptr));
        label_10->setText(QCoreApplication::translate("CFormSetFixClass", "Z", nullptr));
        label_11->setText(QCoreApplication::translate("CFormSetFixClass", "RX", nullptr));
        label_12->setText(QCoreApplication::translate("CFormSetFixClass", "RY", nullptr));
        label_13->setText(QCoreApplication::translate("CFormSetFixClass", "RZ", nullptr));
        pushButton->setText(QCoreApplication::translate("CFormSetFixClass", "\345\256\214\346\210\220", nullptr));
        pushBt_InputModel->setText(QCoreApplication::translate("CFormSetFixClass", "\345\257\274\345\205\245\346\250\241\345\236\213\357\274\232", nullptr));
        label->setText(QCoreApplication::translate("CFormSetFixClass", "\351\203\250\344\273\266\345\220\215\347\247\260\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormSetFixClass: public Ui_CFormSetFixClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSETFIX_H
