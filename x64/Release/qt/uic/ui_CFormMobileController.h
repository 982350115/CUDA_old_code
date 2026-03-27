/********************************************************************************
** Form generated from reading UI file 'CFormMobileController.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMMOBILECONTROLLER_H
#define UI_CFORMMOBILECONTROLLER_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDial>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormMobileControllerClass
{
public:
    QRadioButton *radioBt_move_x;
    QWidget *layoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout_2;
    QLabel *label_3;
    QComboBox *comboBox_toolCoord;
    QLabel *label_4;
    QComboBox *comboBox_toolCoordUnit;
    QHBoxLayout *horizontalLayout_3;
    QLineEdit *lineEdit_T2F1;
    QLineEdit *lineEdit_T2F2;
    QLineEdit *lineEdit_T2F3;
    QLineEdit *lineEdit_T2F4;
    QLineEdit *lineEdit_T2F5;
    QLineEdit *lineEdit_T2F6;
    QLabel *label_11;
    QPushButton *pushBt_backToZero;
    QCheckBox *checkBox_toolCoord;
    QRadioButton *radioBt_move_rz;
    QLabel *label_12;
    QComboBox *comboBox_whichCoord;
    QWidget *layoutWidget_2;
    QVBoxLayout *verticalLayout_3;
    QHBoxLayout *horizontalLayout_6;
    QLabel *label_7;
    QComboBox *comboBox_toolAndReferCoordUnit;
    QHBoxLayout *horizontalLayout_7;
    QLineEdit *lineEdit_T2B1;
    QLineEdit *lineEdit_T2B2;
    QLineEdit *lineEdit_T2B3;
    QLineEdit *lineEdit_T2B4;
    QLineEdit *lineEdit_T2B5;
    QLineEdit *lineEdit_T2B6;
    QWidget *layoutWidget_3;
    QVBoxLayout *verticalLayout_2;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_5;
    QComboBox *comboBox_referCoord;
    QLabel *label_6;
    QComboBox *comboBox_referCoordUnit;
    QHBoxLayout *horizontalLayout_5;
    QLineEdit *lineEdit_R2B1;
    QLineEdit *lineEdit_R2B2;
    QLineEdit *lineEdit_R2B3;
    QLineEdit *lineEdit_R2B4;
    QLineEdit *lineEdit_R2B5;
    QLineEdit *lineEdit_R2B6;
    QLabel *label_9;
    QCheckBox *checkBox_base;
    QCheckBox *checkBox_referCoord;
    QRadioButton *radioBt_move_z;
    QDial *dial_move;
    QLabel *label_10;
    QFrame *line_5;
    QFrame *line;
    QLabel *label_8;
    QLabel *label_14;
    QFrame *line_2;
    QRadioButton *radioBt_move_ry;
    QLabel *label_2;
    QWidget *layoutWidget_4;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_Name;
    QPushButton *pushBt_parameters;
    QFrame *line_3;
    QRadioButton *radioBt_move_rx;
    QCheckBox *checkBox_none;
    QRadioButton *radioBt_move_y;

    void setupUi(QWidget *CFormMobileControllerClass)
    {
        if (CFormMobileControllerClass->objectName().isEmpty())
            CFormMobileControllerClass->setObjectName(QString::fromUtf8("CFormMobileControllerClass"));
        CFormMobileControllerClass->resize(457, 513);
        radioBt_move_x = new QRadioButton(CFormMobileControllerClass);
        radioBt_move_x->setObjectName(QString::fromUtf8("radioBt_move_x"));
        radioBt_move_x->setGeometry(QRect(50, 410, 16, 20));
        layoutWidget = new QWidget(CFormMobileControllerClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 80, 411, 83));
        verticalLayout = new QVBoxLayout(layoutWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        QFont font;
        font.setPointSize(10);
        label_3->setFont(font);

        horizontalLayout_2->addWidget(label_3);

        comboBox_toolCoord = new QComboBox(layoutWidget);
        comboBox_toolCoord->setObjectName(QString::fromUtf8("comboBox_toolCoord"));

        horizontalLayout_2->addWidget(comboBox_toolCoord);

        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setFont(font);

        horizontalLayout_2->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout_2);

        comboBox_toolCoordUnit = new QComboBox(layoutWidget);
        comboBox_toolCoordUnit->setObjectName(QString::fromUtf8("comboBox_toolCoordUnit"));

        verticalLayout->addWidget(comboBox_toolCoordUnit);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lineEdit_T2F1 = new QLineEdit(layoutWidget);
        lineEdit_T2F1->setObjectName(QString::fromUtf8("lineEdit_T2F1"));
        QPalette palette;
        QBrush brush(QColor(255, 85, 127, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Base, brush);
        QBrush brush1(QColor(255, 255, 255, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        QBrush brush2(QColor(240, 240, 240, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F1->setPalette(palette);
        QFont font1;
        font1.setPointSize(9);
        font1.setBold(true);
        lineEdit_T2F1->setFont(font1);
        lineEdit_T2F1->setAutoFillBackground(true);

        horizontalLayout_3->addWidget(lineEdit_T2F1);

        lineEdit_T2F2 = new QLineEdit(layoutWidget);
        lineEdit_T2F2->setObjectName(QString::fromUtf8("lineEdit_T2F2"));
        QPalette palette1;
        QBrush brush3(QColor(255, 170, 127, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F2->setPalette(palette1);
        lineEdit_T2F2->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F2);

        lineEdit_T2F3 = new QLineEdit(layoutWidget);
        lineEdit_T2F3->setObjectName(QString::fromUtf8("lineEdit_T2F3"));
        QPalette palette2;
        QBrush brush4(QColor(255, 255, 0, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F3->setPalette(palette2);
        lineEdit_T2F3->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F3);

        lineEdit_T2F4 = new QLineEdit(layoutWidget);
        lineEdit_T2F4->setObjectName(QString::fromUtf8("lineEdit_T2F4"));
        QPalette palette3;
        QBrush brush5(QColor(170, 255, 0, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette3.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F4->setPalette(palette3);
        lineEdit_T2F4->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F4);

        lineEdit_T2F5 = new QLineEdit(layoutWidget);
        lineEdit_T2F5->setObjectName(QString::fromUtf8("lineEdit_T2F5"));
        QPalette palette4;
        QBrush brush6(QColor(170, 255, 255, 255));
        brush6.setStyle(Qt::SolidPattern);
        palette4.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette4.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F5->setPalette(palette4);
        lineEdit_T2F5->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F5);

        lineEdit_T2F6 = new QLineEdit(layoutWidget);
        lineEdit_T2F6->setObjectName(QString::fromUtf8("lineEdit_T2F6"));
        QPalette palette5;
        QBrush brush7(QColor(170, 170, 255, 255));
        brush7.setStyle(Qt::SolidPattern);
        palette5.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette5.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F6->setPalette(palette5);
        lineEdit_T2F6->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F6);


        verticalLayout->addLayout(horizontalLayout_3);

        label_11 = new QLabel(CFormMobileControllerClass);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(80, 390, 16, 16));
        pushBt_backToZero = new QPushButton(CFormMobileControllerClass);
        pushBt_backToZero->setObjectName(QString::fromUtf8("pushBt_backToZero"));
        pushBt_backToZero->setGeometry(QRect(340, 480, 75, 24));
        checkBox_toolCoord = new QCheckBox(CFormMobileControllerClass);
        checkBox_toolCoord->setObjectName(QString::fromUtf8("checkBox_toolCoord"));
        checkBox_toolCoord->setGeometry(QRect(270, 400, 101, 20));
        radioBt_move_rz = new QRadioButton(CFormMobileControllerClass);
        radioBt_move_rz->setObjectName(QString::fromUtf8("radioBt_move_rz"));
        radioBt_move_rz->setGeometry(QRect(110, 430, 16, 20));
        label_12 = new QLabel(CFormMobileControllerClass);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(110, 390, 16, 16));
        comboBox_whichCoord = new QComboBox(CFormMobileControllerClass);
        comboBox_whichCoord->setObjectName(QString::fromUtf8("comboBox_whichCoord"));
        comboBox_whichCoord->setGeometry(QRect(10, 360, 121, 22));
        layoutWidget_2 = new QWidget(CFormMobileControllerClass);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(10, 250, 411, 80));
        verticalLayout_3 = new QVBoxLayout(layoutWidget_2);
        verticalLayout_3->setSpacing(6);
        verticalLayout_3->setContentsMargins(11, 11, 11, 11);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        verticalLayout_3->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_6 = new QHBoxLayout();
        horizontalLayout_6->setSpacing(6);
        horizontalLayout_6->setObjectName(QString::fromUtf8("horizontalLayout_6"));
        label_7 = new QLabel(layoutWidget_2);
        label_7->setObjectName(QString::fromUtf8("label_7"));
        label_7->setFont(font);

        horizontalLayout_6->addWidget(label_7);


        verticalLayout_3->addLayout(horizontalLayout_6);

        comboBox_toolAndReferCoordUnit = new QComboBox(layoutWidget_2);
        comboBox_toolAndReferCoordUnit->setObjectName(QString::fromUtf8("comboBox_toolAndReferCoordUnit"));

        verticalLayout_3->addWidget(comboBox_toolAndReferCoordUnit);

        horizontalLayout_7 = new QHBoxLayout();
        horizontalLayout_7->setSpacing(6);
        horizontalLayout_7->setObjectName(QString::fromUtf8("horizontalLayout_7"));
        lineEdit_T2B1 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B1->setObjectName(QString::fromUtf8("lineEdit_T2B1"));
        QPalette palette6;
        palette6.setBrush(QPalette::Active, QPalette::Base, brush);
        palette6.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette6.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B1->setPalette(palette6);
        lineEdit_T2B1->setFont(font1);
        lineEdit_T2B1->setAutoFillBackground(false);

        horizontalLayout_7->addWidget(lineEdit_T2B1);

        lineEdit_T2B2 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B2->setObjectName(QString::fromUtf8("lineEdit_T2B2"));
        QPalette palette7;
        palette7.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette7.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette7.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B2->setPalette(palette7);
        lineEdit_T2B2->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B2);

        lineEdit_T2B3 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B3->setObjectName(QString::fromUtf8("lineEdit_T2B3"));
        QPalette palette8;
        palette8.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette8.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette8.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B3->setPalette(palette8);
        lineEdit_T2B3->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B3);

        lineEdit_T2B4 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B4->setObjectName(QString::fromUtf8("lineEdit_T2B4"));
        QPalette palette9;
        palette9.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette9.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette9.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B4->setPalette(palette9);
        lineEdit_T2B4->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B4);

        lineEdit_T2B5 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B5->setObjectName(QString::fromUtf8("lineEdit_T2B5"));
        QPalette palette10;
        palette10.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette10.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette10.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B5->setPalette(palette10);
        lineEdit_T2B5->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B5);

        lineEdit_T2B6 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B6->setObjectName(QString::fromUtf8("lineEdit_T2B6"));
        QPalette palette11;
        palette11.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette11.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette11.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B6->setPalette(palette11);
        lineEdit_T2B6->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B6);


        verticalLayout_3->addLayout(horizontalLayout_7);

        layoutWidget_3 = new QWidget(CFormMobileControllerClass);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(10, 170, 411, 83));
        verticalLayout_2 = new QVBoxLayout(layoutWidget_3);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_5 = new QLabel(layoutWidget_3);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setFont(font);

        horizontalLayout_4->addWidget(label_5);

        comboBox_referCoord = new QComboBox(layoutWidget_3);
        comboBox_referCoord->setObjectName(QString::fromUtf8("comboBox_referCoord"));

        horizontalLayout_4->addWidget(comboBox_referCoord);

        label_6 = new QLabel(layoutWidget_3);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setFont(font);

        horizontalLayout_4->addWidget(label_6);


        verticalLayout_2->addLayout(horizontalLayout_4);

        comboBox_referCoordUnit = new QComboBox(layoutWidget_3);
        comboBox_referCoordUnit->setObjectName(QString::fromUtf8("comboBox_referCoordUnit"));

        verticalLayout_2->addWidget(comboBox_referCoordUnit);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        lineEdit_R2B1 = new QLineEdit(layoutWidget_3);
        lineEdit_R2B1->setObjectName(QString::fromUtf8("lineEdit_R2B1"));
        QPalette palette12;
        palette12.setBrush(QPalette::Active, QPalette::Base, brush);
        palette12.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette12.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B1->setPalette(palette12);
        lineEdit_R2B1->setFont(font1);
        lineEdit_R2B1->setAutoFillBackground(false);

        horizontalLayout_5->addWidget(lineEdit_R2B1);

        lineEdit_R2B2 = new QLineEdit(layoutWidget_3);
        lineEdit_R2B2->setObjectName(QString::fromUtf8("lineEdit_R2B2"));
        QPalette palette13;
        palette13.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette13.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette13.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B2->setPalette(palette13);
        lineEdit_R2B2->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B2);

        lineEdit_R2B3 = new QLineEdit(layoutWidget_3);
        lineEdit_R2B3->setObjectName(QString::fromUtf8("lineEdit_R2B3"));
        QPalette palette14;
        palette14.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette14.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette14.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B3->setPalette(palette14);
        lineEdit_R2B3->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B3);

        lineEdit_R2B4 = new QLineEdit(layoutWidget_3);
        lineEdit_R2B4->setObjectName(QString::fromUtf8("lineEdit_R2B4"));
        QPalette palette15;
        palette15.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette15.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette15.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B4->setPalette(palette15);
        lineEdit_R2B4->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B4);

        lineEdit_R2B5 = new QLineEdit(layoutWidget_3);
        lineEdit_R2B5->setObjectName(QString::fromUtf8("lineEdit_R2B5"));
        QPalette palette16;
        palette16.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette16.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette16.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B5->setPalette(palette16);
        lineEdit_R2B5->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B5);

        lineEdit_R2B6 = new QLineEdit(layoutWidget_3);
        lineEdit_R2B6->setObjectName(QString::fromUtf8("lineEdit_R2B6"));
        QPalette palette17;
        palette17.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette17.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette17.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B6->setPalette(palette17);
        lineEdit_R2B6->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B6);


        verticalLayout_2->addLayout(horizontalLayout_5);

        label_9 = new QLabel(CFormMobileControllerClass);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(10, 430, 31, 16));
        checkBox_base = new QCheckBox(CFormMobileControllerClass);
        checkBox_base->setObjectName(QString::fromUtf8("checkBox_base"));
        checkBox_base->setGeometry(QRect(350, 380, 78, 20));
        checkBox_referCoord = new QCheckBox(CFormMobileControllerClass);
        checkBox_referCoord->setObjectName(QString::fromUtf8("checkBox_referCoord"));
        checkBox_referCoord->setGeometry(QRect(270, 420, 78, 20));
        radioBt_move_z = new QRadioButton(CFormMobileControllerClass);
        radioBt_move_z->setObjectName(QString::fromUtf8("radioBt_move_z"));
        radioBt_move_z->setGeometry(QRect(110, 410, 16, 20));
        dial_move = new QDial(CFormMobileControllerClass);
        dial_move->setObjectName(QString::fromUtf8("dial_move"));
        dial_move->setGeometry(QRect(150, 360, 101, 91));
        label_10 = new QLabel(CFormMobileControllerClass);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(50, 390, 16, 16));
        line_5 = new QFrame(CFormMobileControllerClass);
        line_5->setObjectName(QString::fromUtf8("line_5"));
        line_5->setGeometry(QRect(10, 460, 421, 16));
        line_5->setFrameShape(QFrame::HLine);
        line_5->setFrameShadow(QFrame::Sunken);
        line = new QFrame(CFormMobileControllerClass);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(0, 40, 431, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        label_8 = new QLabel(CFormMobileControllerClass);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(10, 410, 31, 16));
        label_14 = new QLabel(CFormMobileControllerClass);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(270, 360, 61, 16));
        line_2 = new QFrame(CFormMobileControllerClass);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(0, 340, 431, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        radioBt_move_ry = new QRadioButton(CFormMobileControllerClass);
        radioBt_move_ry->setObjectName(QString::fromUtf8("radioBt_move_ry"));
        radioBt_move_ry->setGeometry(QRect(80, 430, 16, 20));
        label_2 = new QLabel(CFormMobileControllerClass);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(11, 50, 105, 20));
        QFont font2;
        font2.setPointSize(11);
        font2.setBold(true);
        label_2->setFont(font2);
        layoutWidget_4 = new QWidget(CFormMobileControllerClass);
        layoutWidget_4->setObjectName(QString::fromUtf8("layoutWidget_4"));
        layoutWidget_4->setGeometry(QRect(10, 10, 411, 26));
        horizontalLayout = new QHBoxLayout(layoutWidget_4);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget_4);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_Name = new QLineEdit(layoutWidget_4);
        lineEdit_Name->setObjectName(QString::fromUtf8("lineEdit_Name"));
        lineEdit_Name->setReadOnly(true);

        horizontalLayout->addWidget(lineEdit_Name);

        pushBt_parameters = new QPushButton(layoutWidget_4);
        pushBt_parameters->setObjectName(QString::fromUtf8("pushBt_parameters"));

        horizontalLayout->addWidget(pushBt_parameters);

        line_3 = new QFrame(CFormMobileControllerClass);
        line_3->setObjectName(QString::fromUtf8("line_3"));
        line_3->setGeometry(QRect(250, 360, 20, 91));
        line_3->setFrameShape(QFrame::VLine);
        line_3->setFrameShadow(QFrame::Sunken);
        radioBt_move_rx = new QRadioButton(CFormMobileControllerClass);
        radioBt_move_rx->setObjectName(QString::fromUtf8("radioBt_move_rx"));
        radioBt_move_rx->setGeometry(QRect(50, 430, 16, 20));
        checkBox_none = new QCheckBox(CFormMobileControllerClass);
        checkBox_none->setObjectName(QString::fromUtf8("checkBox_none"));
        checkBox_none->setGeometry(QRect(270, 380, 78, 20));
        radioBt_move_y = new QRadioButton(CFormMobileControllerClass);
        radioBt_move_y->setObjectName(QString::fromUtf8("radioBt_move_y"));
        radioBt_move_y->setGeometry(QRect(80, 410, 16, 20));

        retranslateUi(CFormMobileControllerClass);
        QObject::connect(pushBt_backToZero, SIGNAL(clicked()), CFormMobileControllerClass, SLOT(slotMoveBack()));
        QObject::connect(comboBox_whichCoord, SIGNAL(currentIndexChanged(int)), CFormMobileControllerClass, SLOT(slotReferenceFrame(int)));
        QObject::connect(radioBt_move_x, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotRadioX(bool)));
        QObject::connect(radioBt_move_y, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotRadioY(bool)));
        QObject::connect(radioBt_move_z, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotRadioZ(bool)));
        QObject::connect(radioBt_move_rx, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotRadioRX(bool)));
        QObject::connect(radioBt_move_ry, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotRadioRY(bool)));
        QObject::connect(radioBt_move_rz, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotRadioRZ(bool)));
        QObject::connect(dial_move, SIGNAL(sliderMoved(int)), CFormMobileControllerClass, SLOT(slotDialMove(int)));
        QObject::connect(checkBox_none, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotCoordNone(bool)));
        QObject::connect(checkBox_base, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotCoordBase(bool)));
        QObject::connect(checkBox_referCoord, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotCoordRefer(bool)));
        QObject::connect(checkBox_toolCoord, SIGNAL(clicked(bool)), CFormMobileControllerClass, SLOT(slotCoordTool(bool)));

        QMetaObject::connectSlotsByName(CFormMobileControllerClass);
    } // setupUi

    void retranslateUi(QWidget *CFormMobileControllerClass)
    {
        CFormMobileControllerClass->setWindowTitle(QCoreApplication::translate("CFormMobileControllerClass", "CFormMobileController", nullptr));
        radioBt_move_x->setText(QString());
        label_3->setText(QCoreApplication::translate("CFormMobileControllerClass", "\347\247\273\345\212\250\344\275\223\345\235\220\346\240\207\347\263\273", nullptr));
        label_4->setText(QCoreApplication::translate("CFormMobileControllerClass", "\347\233\270\345\257\271\344\272\216\344\270\226\347\225\214\345\235\220\346\240\207\347\263\273", nullptr));
        label_11->setText(QCoreApplication::translate("CFormMobileControllerClass", "Y", nullptr));
        pushBt_backToZero->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\210\235\345\247\213\344\275\215\347\275\256", nullptr));
        checkBox_toolCoord->setText(QCoreApplication::translate("CFormMobileControllerClass", "\347\247\273\345\212\250\344\275\223\345\235\220\346\240\207\347\263\273", nullptr));
        radioBt_move_rz->setText(QString());
        label_12->setText(QCoreApplication::translate("CFormMobileControllerClass", "Z", nullptr));
        label_7->setText(QCoreApplication::translate("CFormMobileControllerClass", "\347\247\273\345\212\250\344\275\223\345\235\220\346\240\207\347\263\273\347\233\270\345\257\271\344\272\216\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        label_5->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        label_6->setText(QCoreApplication::translate("CFormMobileControllerClass", "\347\233\270\345\257\271\344\272\216\344\270\226\347\225\214\345\235\220\346\240\207\347\263\273", nullptr));
        label_9->setText(QCoreApplication::translate("CFormMobileControllerClass", "\346\227\213\350\275\254", nullptr));
        checkBox_base->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\237\272\345\272\247\357\274\2100\357\274\211", nullptr));
        checkBox_referCoord->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        radioBt_move_z->setText(QString());
        label_10->setText(QCoreApplication::translate("CFormMobileControllerClass", "X", nullptr));
        label_8->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\271\263\347\247\273", nullptr));
        label_14->setText(QCoreApplication::translate("CFormMobileControllerClass", "\346\230\276\347\244\272\345\235\220\346\240\207\347\263\273", nullptr));
        radioBt_move_ry->setText(QString());
        label_2->setText(QCoreApplication::translate("CFormMobileControllerClass", "\347\233\264\350\247\222\345\235\220\346\240\207\347\263\273\346\211\213\345\212\250", nullptr));
        label->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\220\215\347\247\260\357\274\232", nullptr));
        pushBt_parameters->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\217\202\346\225\260", nullptr));
        radioBt_move_rx->setText(QString());
        checkBox_none->setText(QCoreApplication::translate("CFormMobileControllerClass", "\345\205\250\351\203\250/\346\227\240", nullptr));
        radioBt_move_y->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CFormMobileControllerClass: public Ui_CFormMobileControllerClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMMOBILECONTROLLER_H
