/********************************************************************************
** Form generated from reading UI file 'CFormSetMobile.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSETMOBILE_H
#define UI_CFORMSETMOBILE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormSetMobileClass
{
public:
    QGroupBox *groupBox;
    QVBoxLayout *verticalLayout_2;
    QLabel *label_graph_mobile;
    QPushButton *pushBt_UploadGraph;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout;
    QCheckBox *checkBox_x;
    QCheckBox *checkBox_y;
    QCheckBox *checkBox_z;
    QCheckBox *checkBox_rx;
    QCheckBox *checkBox_ry;
    QCheckBox *checkBox_rz;
    QGroupBox *groupBox_3;
    QGridLayout *gridLayout;
    QLabel *label_12;
    QLabel *label_10;
    QLineEdit *lineEdit_Gy;
    QLabel *label_9;
    QLabel *label_11;
    QLabel *label_3;
    QLineEdit *lineEdit_Gry;
    QLineEdit *lineEdit_Gx;
    QLabel *label_7;
    QLabel *label_8;
    QLabel *label_5;
    QLabel *label;
    QLabel *label_4;
    QLineEdit *lineEdit_Gz;
    QLabel *label_2;
    QLineEdit *lineEdit_Grz;
    QLabel *label_6;
    QLineEdit *lineEdit_Grx;
    QGroupBox *groupBox_4;
    QTableWidget *tableWidget_inputModel;
    QPushButton *pushBt_InputModel;
    QGroupBox *groupBox_5;
    QTableWidget *tableWidget_flange;
    QLabel *label_14;
    QLabel *label_15;
    QLabel *label_16;
    QLabel *label_17;
    QLabel *label_18;
    QLabel *label_19;
    QLabel *label_20;
    QLineEdit *lineEdit_Frz;
    QLabel *label_21;
    QLabel *label_22;
    QLabel *label_23;
    QLineEdit *lineEdit_Fry;
    QLineEdit *lineEdit_Fx;
    QLabel *label_24;
    QLineEdit *lineEdit_Frx;
    QLabel *label_25;
    QLineEdit *lineEdit_Fy;
    QLineEdit *lineEdit_Fz;
    QPushButton *pushBt_addFlange;
    QWidget *layoutWidget;
    QHBoxLayout *horizontalLayout;
    QLabel *label_13;
    QLineEdit *lineEdit_fileName;
    QPushButton *pushButton;

    void setupUi(QDialog *CFormSetMobileClass)
    {
        if (CFormSetMobileClass->objectName().isEmpty())
            CFormSetMobileClass->setObjectName(QString::fromUtf8("CFormSetMobileClass"));
        CFormSetMobileClass->resize(424, 835);
        groupBox = new QGroupBox(CFormSetMobileClass);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(10, 10, 171, 231));
        verticalLayout_2 = new QVBoxLayout(groupBox);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        label_graph_mobile = new QLabel(groupBox);
        label_graph_mobile->setObjectName(QString::fromUtf8("label_graph_mobile"));
        label_graph_mobile->setScaledContents(false);
        label_graph_mobile->setMargin(0);

        verticalLayout_2->addWidget(label_graph_mobile);

        pushBt_UploadGraph = new QPushButton(groupBox);
        pushBt_UploadGraph->setObjectName(QString::fromUtf8("pushBt_UploadGraph"));

        verticalLayout_2->addWidget(pushBt_UploadGraph);

        groupBox_2 = new QGroupBox(CFormSetMobileClass);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        groupBox_2->setGeometry(QRect(190, 10, 81, 231));
        verticalLayout = new QVBoxLayout(groupBox_2);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        checkBox_x = new QCheckBox(groupBox_2);
        checkBox_x->setObjectName(QString::fromUtf8("checkBox_x"));
        checkBox_x->setChecked(true);

        verticalLayout->addWidget(checkBox_x);

        checkBox_y = new QCheckBox(groupBox_2);
        checkBox_y->setObjectName(QString::fromUtf8("checkBox_y"));
        checkBox_y->setChecked(true);

        verticalLayout->addWidget(checkBox_y);

        checkBox_z = new QCheckBox(groupBox_2);
        checkBox_z->setObjectName(QString::fromUtf8("checkBox_z"));
        checkBox_z->setChecked(true);

        verticalLayout->addWidget(checkBox_z);

        checkBox_rx = new QCheckBox(groupBox_2);
        checkBox_rx->setObjectName(QString::fromUtf8("checkBox_rx"));
        checkBox_rx->setChecked(true);

        verticalLayout->addWidget(checkBox_rx);

        checkBox_ry = new QCheckBox(groupBox_2);
        checkBox_ry->setObjectName(QString::fromUtf8("checkBox_ry"));
        checkBox_ry->setChecked(true);

        verticalLayout->addWidget(checkBox_ry);

        checkBox_rz = new QCheckBox(groupBox_2);
        checkBox_rz->setObjectName(QString::fromUtf8("checkBox_rz"));
        checkBox_rz->setChecked(true);

        verticalLayout->addWidget(checkBox_rz);

        groupBox_3 = new QGroupBox(CFormSetMobileClass);
        groupBox_3->setObjectName(QString::fromUtf8("groupBox_3"));
        groupBox_3->setGeometry(QRect(280, 10, 131, 231));
        gridLayout = new QGridLayout(groupBox_3);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_12 = new QLabel(groupBox_3);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout->addWidget(label_12, 5, 2, 1, 1);

        label_10 = new QLabel(groupBox_3);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        gridLayout->addWidget(label_10, 3, 2, 1, 1);

        lineEdit_Gy = new QLineEdit(groupBox_3);
        lineEdit_Gy->setObjectName(QString::fromUtf8("lineEdit_Gy"));

        gridLayout->addWidget(lineEdit_Gy, 1, 1, 1, 1);

        label_9 = new QLabel(groupBox_3);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout->addWidget(label_9, 2, 2, 1, 1);

        label_11 = new QLabel(groupBox_3);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout->addWidget(label_11, 4, 2, 1, 1);

        label_3 = new QLabel(groupBox_3);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 2, 0, 1, 1);

        lineEdit_Gry = new QLineEdit(groupBox_3);
        lineEdit_Gry->setObjectName(QString::fromUtf8("lineEdit_Gry"));

        gridLayout->addWidget(lineEdit_Gry, 4, 1, 1, 1);

        lineEdit_Gx = new QLineEdit(groupBox_3);
        lineEdit_Gx->setObjectName(QString::fromUtf8("lineEdit_Gx"));

        gridLayout->addWidget(lineEdit_Gx, 0, 1, 1, 1);

        label_7 = new QLabel(groupBox_3);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        gridLayout->addWidget(label_7, 0, 2, 1, 1);

        label_8 = new QLabel(groupBox_3);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout->addWidget(label_8, 1, 2, 1, 1);

        label_5 = new QLabel(groupBox_3);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout->addWidget(label_5, 4, 0, 1, 1);

        label = new QLabel(groupBox_3);
        label->setObjectName(QString::fromUtf8("label"));

        gridLayout->addWidget(label, 0, 0, 1, 1);

        label_4 = new QLabel(groupBox_3);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 3, 0, 1, 1);

        lineEdit_Gz = new QLineEdit(groupBox_3);
        lineEdit_Gz->setObjectName(QString::fromUtf8("lineEdit_Gz"));

        gridLayout->addWidget(lineEdit_Gz, 2, 1, 1, 1);

        label_2 = new QLabel(groupBox_3);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 1, 0, 1, 1);

        lineEdit_Grz = new QLineEdit(groupBox_3);
        lineEdit_Grz->setObjectName(QString::fromUtf8("lineEdit_Grz"));

        gridLayout->addWidget(lineEdit_Grz, 5, 1, 1, 1);

        label_6 = new QLabel(groupBox_3);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        gridLayout->addWidget(label_6, 5, 0, 1, 1);

        lineEdit_Grx = new QLineEdit(groupBox_3);
        lineEdit_Grx->setObjectName(QString::fromUtf8("lineEdit_Grx"));

        gridLayout->addWidget(lineEdit_Grx, 3, 1, 1, 1);

        groupBox_4 = new QGroupBox(CFormSetMobileClass);
        groupBox_4->setObjectName(QString::fromUtf8("groupBox_4"));
        groupBox_4->setGeometry(QRect(10, 520, 401, 231));
        tableWidget_inputModel = new QTableWidget(groupBox_4);
        tableWidget_inputModel->setObjectName(QString::fromUtf8("tableWidget_inputModel"));
        tableWidget_inputModel->setGeometry(QRect(10, 20, 381, 171));
        tableWidget_inputModel->setColumnCount(0);
        pushBt_InputModel = new QPushButton(groupBox_4);
        pushBt_InputModel->setObjectName(QString::fromUtf8("pushBt_InputModel"));
        pushBt_InputModel->setGeometry(QRect(160, 200, 75, 24));
        groupBox_5 = new QGroupBox(CFormSetMobileClass);
        groupBox_5->setObjectName(QString::fromUtf8("groupBox_5"));
        groupBox_5->setGeometry(QRect(10, 240, 401, 271));
        tableWidget_flange = new QTableWidget(groupBox_5);
        tableWidget_flange->setObjectName(QString::fromUtf8("tableWidget_flange"));
        tableWidget_flange->setGeometry(QRect(10, 30, 251, 231));
        tableWidget_flange->setColumnCount(0);
        label_14 = new QLabel(groupBox_5);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(370, 30, 22, 21));
        label_15 = new QLabel(groupBox_5);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setGeometry(QRect(281, 94, 19, 21));
        label_16 = new QLabel(groupBox_5);
        label_16->setObjectName(QString::fromUtf8("label_16"));
        label_16->setGeometry(QRect(370, 62, 22, 21));
        label_17 = new QLabel(groupBox_5);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setGeometry(QRect(281, 30, 19, 21));
        label_18 = new QLabel(groupBox_5);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setGeometry(QRect(281, 62, 19, 21));
        label_19 = new QLabel(groupBox_5);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setGeometry(QRect(370, 158, 22, 21));
        label_20 = new QLabel(groupBox_5);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setGeometry(QRect(370, 94, 22, 21));
        lineEdit_Frz = new QLineEdit(groupBox_5);
        lineEdit_Frz->setObjectName(QString::fromUtf8("lineEdit_Frz"));
        lineEdit_Frz->setGeometry(QRect(306, 190, 58, 21));
        label_21 = new QLabel(groupBox_5);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setGeometry(QRect(370, 190, 22, 21));
        label_22 = new QLabel(groupBox_5);
        label_22->setObjectName(QString::fromUtf8("label_22"));
        label_22->setGeometry(QRect(281, 126, 19, 21));
        label_23 = new QLabel(groupBox_5);
        label_23->setObjectName(QString::fromUtf8("label_23"));
        label_23->setGeometry(QRect(370, 126, 22, 21));
        lineEdit_Fry = new QLineEdit(groupBox_5);
        lineEdit_Fry->setObjectName(QString::fromUtf8("lineEdit_Fry"));
        lineEdit_Fry->setGeometry(QRect(306, 158, 58, 21));
        lineEdit_Fx = new QLineEdit(groupBox_5);
        lineEdit_Fx->setObjectName(QString::fromUtf8("lineEdit_Fx"));
        lineEdit_Fx->setGeometry(QRect(306, 30, 58, 21));
        label_24 = new QLabel(groupBox_5);
        label_24->setObjectName(QString::fromUtf8("label_24"));
        label_24->setGeometry(QRect(281, 158, 19, 21));
        lineEdit_Frx = new QLineEdit(groupBox_5);
        lineEdit_Frx->setObjectName(QString::fromUtf8("lineEdit_Frx"));
        lineEdit_Frx->setGeometry(QRect(306, 126, 58, 21));
        label_25 = new QLabel(groupBox_5);
        label_25->setObjectName(QString::fromUtf8("label_25"));
        label_25->setGeometry(QRect(281, 190, 19, 21));
        lineEdit_Fy = new QLineEdit(groupBox_5);
        lineEdit_Fy->setObjectName(QString::fromUtf8("lineEdit_Fy"));
        lineEdit_Fy->setGeometry(QRect(306, 62, 58, 21));
        lineEdit_Fz = new QLineEdit(groupBox_5);
        lineEdit_Fz->setObjectName(QString::fromUtf8("lineEdit_Fz"));
        lineEdit_Fz->setGeometry(QRect(306, 94, 58, 21));
        pushBt_addFlange = new QPushButton(groupBox_5);
        pushBt_addFlange->setObjectName(QString::fromUtf8("pushBt_addFlange"));
        pushBt_addFlange->setGeometry(QRect(280, 230, 111, 24));
        layoutWidget = new QWidget(CFormSetMobileClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 770, 401, 26));
        horizontalLayout = new QHBoxLayout(layoutWidget);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label_13 = new QLabel(layoutWidget);
        label_13->setObjectName(QString::fromUtf8("label_13"));

        horizontalLayout->addWidget(label_13);

        lineEdit_fileName = new QLineEdit(layoutWidget);
        lineEdit_fileName->setObjectName(QString::fromUtf8("lineEdit_fileName"));

        horizontalLayout->addWidget(lineEdit_fileName);

        pushButton = new QPushButton(layoutWidget);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        horizontalLayout->addWidget(pushButton);


        retranslateUi(CFormSetMobileClass);
        QObject::connect(pushBt_UploadGraph, SIGNAL(clicked()), CFormSetMobileClass, SLOT(slotUploadPicture()));
        QObject::connect(checkBox_x, SIGNAL(clicked(bool)), CFormSetMobileClass, SLOT(slotCheckX(bool)));
        QObject::connect(checkBox_y, SIGNAL(clicked(bool)), CFormSetMobileClass, SLOT(slotCheckY(bool)));
        QObject::connect(checkBox_z, SIGNAL(clicked(bool)), CFormSetMobileClass, SLOT(slotCheckZ(bool)));
        QObject::connect(checkBox_rx, SIGNAL(clicked(bool)), CFormSetMobileClass, SLOT(slotCheckRX(bool)));
        QObject::connect(checkBox_ry, SIGNAL(clicked(bool)), CFormSetMobileClass, SLOT(slotCheckRY(bool)));
        QObject::connect(checkBox_rz, SIGNAL(clicked(bool)), CFormSetMobileClass, SLOT(slotCheckRZ(bool)));
        QObject::connect(pushBt_addFlange, SIGNAL(clicked()), CFormSetMobileClass, SLOT(slotAddFlange()));
        QObject::connect(pushBt_InputModel, SIGNAL(clicked()), CFormSetMobileClass, SLOT(slotInputModel()));
        QObject::connect(pushButton, SIGNAL(clicked()), CFormSetMobileClass, SLOT(slotSave()));

        QMetaObject::connectSlotsByName(CFormSetMobileClass);
    } // setupUi

    void retranslateUi(QDialog *CFormSetMobileClass)
    {
        CFormSetMobileClass->setWindowTitle(QCoreApplication::translate("CFormSetMobileClass", "CFormSetMobile", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormSetMobileClass", "\345\233\276\347\211\207", nullptr));
        label_graph_mobile->setText(QCoreApplication::translate("CFormSetMobileClass", "TextLabel", nullptr));
        pushBt_UploadGraph->setText(QCoreApplication::translate("CFormSetMobileClass", "\344\270\212\344\274\240\345\233\276\347\211\207", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("CFormSetMobileClass", "\350\207\252\347\224\261\345\272\246", nullptr));
        checkBox_x->setText(QCoreApplication::translate("CFormSetMobileClass", "X\345\271\263\345\212\250", nullptr));
        checkBox_y->setText(QCoreApplication::translate("CFormSetMobileClass", "Y\345\271\263\345\212\250", nullptr));
        checkBox_z->setText(QCoreApplication::translate("CFormSetMobileClass", "Z\345\271\263\345\212\250", nullptr));
        checkBox_rx->setText(QCoreApplication::translate("CFormSetMobileClass", "X\350\275\254\345\212\250", nullptr));
        checkBox_ry->setText(QCoreApplication::translate("CFormSetMobileClass", "Y\350\275\254\345\212\250", nullptr));
        checkBox_rz->setText(QCoreApplication::translate("CFormSetMobileClass", "Z\350\275\254\345\212\250", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("CFormSetMobileClass", "\344\270\216\344\270\226\347\225\214\345\235\220\346\240\207\347\263\273\345\205\263\347\263\273", nullptr));
        label_12->setText(QCoreApplication::translate("CFormSetMobileClass", "\302\260", nullptr));
        label_10->setText(QCoreApplication::translate("CFormSetMobileClass", "\302\260", nullptr));
        lineEdit_Gy->setText(QCoreApplication::translate("CFormSetMobileClass", "0", nullptr));
        label_9->setText(QCoreApplication::translate("CFormSetMobileClass", "mm", nullptr));
        label_11->setText(QCoreApplication::translate("CFormSetMobileClass", "\302\260", nullptr));
        label_3->setText(QCoreApplication::translate("CFormSetMobileClass", "Z:", nullptr));
        lineEdit_Gry->setText(QCoreApplication::translate("CFormSetMobileClass", "0", nullptr));
        lineEdit_Gx->setText(QCoreApplication::translate("CFormSetMobileClass", "0", nullptr));
        label_7->setText(QCoreApplication::translate("CFormSetMobileClass", "mm", nullptr));
        label_8->setText(QCoreApplication::translate("CFormSetMobileClass", "mm", nullptr));
        label_5->setText(QCoreApplication::translate("CFormSetMobileClass", "RY:", nullptr));
        label->setText(QCoreApplication::translate("CFormSetMobileClass", "X:", nullptr));
        label_4->setText(QCoreApplication::translate("CFormSetMobileClass", "RX:", nullptr));
        lineEdit_Gz->setText(QCoreApplication::translate("CFormSetMobileClass", "0", nullptr));
        label_2->setText(QCoreApplication::translate("CFormSetMobileClass", "Y:", nullptr));
        lineEdit_Grz->setText(QCoreApplication::translate("CFormSetMobileClass", "0", nullptr));
        label_6->setText(QCoreApplication::translate("CFormSetMobileClass", "RZ:", nullptr));
        lineEdit_Grx->setText(QCoreApplication::translate("CFormSetMobileClass", "0", nullptr));
        groupBox_4->setTitle(QCoreApplication::translate("CFormSetMobileClass", "\346\250\241\345\236\213\345\257\274\345\205\245", nullptr));
        pushBt_InputModel->setText(QCoreApplication::translate("CFormSetMobileClass", "\345\257\274\345\205\245\346\250\241\345\236\213", nullptr));
        groupBox_5->setTitle(QCoreApplication::translate("CFormSetMobileClass", "\346\263\225\345\205\260\344\270\216\346\234\272\345\231\250\344\272\272\345\237\272\345\235\220\346\240\207\347\263\273\344\275\215\345\247\277\345\205\263\347\263\273", nullptr));
        label_14->setText(QCoreApplication::translate("CFormSetMobileClass", "mm", nullptr));
        label_15->setText(QCoreApplication::translate("CFormSetMobileClass", "Z:", nullptr));
        label_16->setText(QCoreApplication::translate("CFormSetMobileClass", "mm", nullptr));
        label_17->setText(QCoreApplication::translate("CFormSetMobileClass", "X:", nullptr));
        label_18->setText(QCoreApplication::translate("CFormSetMobileClass", "Y:", nullptr));
        label_19->setText(QCoreApplication::translate("CFormSetMobileClass", "\302\260", nullptr));
        label_20->setText(QCoreApplication::translate("CFormSetMobileClass", "mm", nullptr));
        label_21->setText(QCoreApplication::translate("CFormSetMobileClass", "\302\260", nullptr));
        label_22->setText(QCoreApplication::translate("CFormSetMobileClass", "RX:", nullptr));
        label_23->setText(QCoreApplication::translate("CFormSetMobileClass", "\302\260", nullptr));
        label_24->setText(QCoreApplication::translate("CFormSetMobileClass", "RY:", nullptr));
        label_25->setText(QCoreApplication::translate("CFormSetMobileClass", "RZ:", nullptr));
        pushBt_addFlange->setText(QCoreApplication::translate("CFormSetMobileClass", "\345\242\236\345\212\240", nullptr));
        label_13->setText(QCoreApplication::translate("CFormSetMobileClass", "\347\247\273\345\212\250\346\234\272\345\231\250\344\272\272\345\220\215\347\247\260\357\274\232", nullptr));
        pushButton->setText(QCoreApplication::translate("CFormSetMobileClass", "\347\241\256\350\256\244\344\277\235\345\255\230", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormSetMobileClass: public Ui_CFormSetMobileClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSETMOBILE_H
