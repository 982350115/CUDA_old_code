/********************************************************************************
** Form generated from reading UI file 'CFormHaptic.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMHAPTIC_H
#define UI_CFORMHAPTIC_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormHapticClass
{
public:
    QFrame *line_4;
    QCheckBox *checkBox_J2;
    QCheckBox *checkBox_J5;
    QRadioButton *radioBt_wrist;
    QLabel *label_14;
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
    QCheckBox *checkBox_J6;
    QRadioButton *radioBt_no;
    QCheckBox *checkBox_base;
    QCheckBox *checkBox_J3;
    QCheckBox *checkBox_J1;
    QCheckBox *checkBox_toolCoord;
    QWidget *layoutWidget;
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
    QCheckBox *checkBox_J4;
    QLabel *label_13;
    QCheckBox *checkBox_referCoord;
    QWidget *layoutWidget_3;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_Name;
    QPushButton *pushBt_parameters;
    QLabel *label_2;
    QFrame *line;
    QComboBox *comboBox_whichCoord;
    QFrame *line_2;
    QCheckBox *checkBox_none;
    QRadioButton *radioBt_flank;
    QWidget *layoutWidget_4;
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
    QRadioButton *radioBt_currentTool;
    QCheckBox *checkBox_robotFlank;
    QFrame *line_5;
    QPushButton *pushBt_connect;
    QPushButton *pushBt_disconnect;
    QFrame *line_6;
    QLabel *label_15;
    QFrame *line_3;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QVBoxLayout *verticalLayout_6;
    QGroupBox *groupBox_2;
    QVBoxLayout *verticalLayout_4;
    QRadioButton *radioBt_keepForce_none;
    QRadioButton *radioBt_keepForce_cone;
    QRadioButton *radioBt_keepForce_paraboloid;
    QVBoxLayout *verticalLayout_5;
    QCheckBox *checkBox;
    QCheckBox *checkBox_2;
    QCheckBox *checkBox_3;
    QCheckBox *checkBox_4;
    QCheckBox *checkBox_5;
    QComboBox *comboBox_force;
    QLabel *label_8;
    QLineEdit *lineEdit_Force_x;
    QLabel *label_12;
    QLineEdit *lineEdit_Torque_x;
    QLabel *label_9;
    QLineEdit *lineEdit_Force_y;
    QLabel *label_16;
    QLineEdit *lineEdit_Torque_y;
    QLabel *label_10;
    QLineEdit *lineEdit_Force_z;
    QLabel *label_11;
    QLineEdit *lineEdit_Torque_z;
    QLabel *label_force_graph;

    void setupUi(QWidget *CFormHapticClass)
    {
        if (CFormHapticClass->objectName().isEmpty())
            CFormHapticClass->setObjectName(QString::fromUtf8("CFormHapticClass"));
        CFormHapticClass->resize(434, 866);
        line_4 = new QFrame(CFormHapticClass);
        line_4->setObjectName(QString::fromUtf8("line_4"));
        line_4->setGeometry(QRect(180, 410, 20, 121));
        line_4->setFrameShape(QFrame::VLine);
        line_4->setFrameShadow(QFrame::Sunken);
        checkBox_J2 = new QCheckBox(CFormHapticClass);
        checkBox_J2->setObjectName(QString::fromUtf8("checkBox_J2"));
        checkBox_J2->setGeometry(QRect(290, 490, 41, 20));
        checkBox_J5 = new QCheckBox(CFormHapticClass);
        checkBox_J5->setObjectName(QString::fromUtf8("checkBox_J5"));
        checkBox_J5->setGeometry(QRect(290, 510, 41, 20));
        radioBt_wrist = new QRadioButton(CFormHapticClass);
        radioBt_wrist->setObjectName(QString::fromUtf8("radioBt_wrist"));
        radioBt_wrist->setGeometry(QRect(50, 460, 94, 20));
        label_14 = new QLabel(CFormHapticClass);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(230, 410, 61, 16));
        layoutWidget_2 = new QWidget(CFormHapticClass);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(10, 310, 411, 80));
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
        QFont font;
        font.setPointSize(10);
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
        lineEdit_T2B1->setPalette(palette);
        QFont font1;
        font1.setPointSize(9);
        font1.setBold(true);
        lineEdit_T2B1->setFont(font1);
        lineEdit_T2B1->setAutoFillBackground(false);

        horizontalLayout_7->addWidget(lineEdit_T2B1);

        lineEdit_T2B2 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B2->setObjectName(QString::fromUtf8("lineEdit_T2B2"));
        QPalette palette1;
        QBrush brush3(QColor(255, 170, 127, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B2->setPalette(palette1);
        lineEdit_T2B2->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B2);

        lineEdit_T2B3 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B3->setObjectName(QString::fromUtf8("lineEdit_T2B3"));
        QPalette palette2;
        QBrush brush4(QColor(255, 255, 0, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B3->setPalette(palette2);
        lineEdit_T2B3->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B3);

        lineEdit_T2B4 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B4->setObjectName(QString::fromUtf8("lineEdit_T2B4"));
        QPalette palette3;
        QBrush brush5(QColor(170, 255, 0, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette3.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B4->setPalette(palette3);
        lineEdit_T2B4->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B4);

        lineEdit_T2B5 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B5->setObjectName(QString::fromUtf8("lineEdit_T2B5"));
        QPalette palette4;
        QBrush brush6(QColor(170, 255, 255, 255));
        brush6.setStyle(Qt::SolidPattern);
        palette4.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette4.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B5->setPalette(palette4);
        lineEdit_T2B5->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B5);

        lineEdit_T2B6 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B6->setObjectName(QString::fromUtf8("lineEdit_T2B6"));
        QPalette palette5;
        QBrush brush7(QColor(170, 170, 255, 255));
        brush7.setStyle(Qt::SolidPattern);
        palette5.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette5.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B6->setPalette(palette5);
        lineEdit_T2B6->setFont(font1);

        horizontalLayout_7->addWidget(lineEdit_T2B6);


        verticalLayout_3->addLayout(horizontalLayout_7);

        checkBox_J6 = new QCheckBox(CFormHapticClass);
        checkBox_J6->setObjectName(QString::fromUtf8("checkBox_J6"));
        checkBox_J6->setGeometry(QRect(350, 510, 41, 20));
        radioBt_no = new QRadioButton(CFormHapticClass);
        radioBt_no->setObjectName(QString::fromUtf8("radioBt_no"));
        radioBt_no->setGeometry(QRect(50, 440, 94, 20));
        checkBox_base = new QCheckBox(CFormHapticClass);
        checkBox_base->setObjectName(QString::fromUtf8("checkBox_base"));
        checkBox_base->setGeometry(QRect(320, 430, 78, 20));
        checkBox_J3 = new QCheckBox(CFormHapticClass);
        checkBox_J3->setObjectName(QString::fromUtf8("checkBox_J3"));
        checkBox_J3->setGeometry(QRect(350, 490, 41, 20));
        checkBox_J1 = new QCheckBox(CFormHapticClass);
        checkBox_J1->setObjectName(QString::fromUtf8("checkBox_J1"));
        checkBox_J1->setGeometry(QRect(230, 490, 41, 20));
        checkBox_toolCoord = new QCheckBox(CFormHapticClass);
        checkBox_toolCoord->setObjectName(QString::fromUtf8("checkBox_toolCoord"));
        checkBox_toolCoord->setGeometry(QRect(230, 450, 78, 20));
        layoutWidget = new QWidget(CFormHapticClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(10, 230, 411, 83));
        verticalLayout_2 = new QVBoxLayout(layoutWidget);
        verticalLayout_2->setSpacing(6);
        verticalLayout_2->setContentsMargins(11, 11, 11, 11);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        verticalLayout_2->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setFont(font);

        horizontalLayout_4->addWidget(label_5);

        comboBox_referCoord = new QComboBox(layoutWidget);
        comboBox_referCoord->setObjectName(QString::fromUtf8("comboBox_referCoord"));

        horizontalLayout_4->addWidget(comboBox_referCoord);

        label_6 = new QLabel(layoutWidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setFont(font);

        horizontalLayout_4->addWidget(label_6);


        verticalLayout_2->addLayout(horizontalLayout_4);

        comboBox_referCoordUnit = new QComboBox(layoutWidget);
        comboBox_referCoordUnit->setObjectName(QString::fromUtf8("comboBox_referCoordUnit"));

        verticalLayout_2->addWidget(comboBox_referCoordUnit);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        lineEdit_R2B1 = new QLineEdit(layoutWidget);
        lineEdit_R2B1->setObjectName(QString::fromUtf8("lineEdit_R2B1"));
        QPalette palette6;
        palette6.setBrush(QPalette::Active, QPalette::Base, brush);
        palette6.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette6.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B1->setPalette(palette6);
        lineEdit_R2B1->setFont(font1);
        lineEdit_R2B1->setAutoFillBackground(false);

        horizontalLayout_5->addWidget(lineEdit_R2B1);

        lineEdit_R2B2 = new QLineEdit(layoutWidget);
        lineEdit_R2B2->setObjectName(QString::fromUtf8("lineEdit_R2B2"));
        QPalette palette7;
        palette7.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette7.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette7.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B2->setPalette(palette7);
        lineEdit_R2B2->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B2);

        lineEdit_R2B3 = new QLineEdit(layoutWidget);
        lineEdit_R2B3->setObjectName(QString::fromUtf8("lineEdit_R2B3"));
        QPalette palette8;
        palette8.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette8.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette8.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B3->setPalette(palette8);
        lineEdit_R2B3->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B3);

        lineEdit_R2B4 = new QLineEdit(layoutWidget);
        lineEdit_R2B4->setObjectName(QString::fromUtf8("lineEdit_R2B4"));
        QPalette palette9;
        palette9.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette9.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette9.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B4->setPalette(palette9);
        lineEdit_R2B4->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B4);

        lineEdit_R2B5 = new QLineEdit(layoutWidget);
        lineEdit_R2B5->setObjectName(QString::fromUtf8("lineEdit_R2B5"));
        QPalette palette10;
        palette10.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette10.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette10.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B5->setPalette(palette10);
        lineEdit_R2B5->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B5);

        lineEdit_R2B6 = new QLineEdit(layoutWidget);
        lineEdit_R2B6->setObjectName(QString::fromUtf8("lineEdit_R2B6"));
        QPalette palette11;
        palette11.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette11.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette11.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B6->setPalette(palette11);
        lineEdit_R2B6->setFont(font1);

        horizontalLayout_5->addWidget(lineEdit_R2B6);


        verticalLayout_2->addLayout(horizontalLayout_5);

        checkBox_J4 = new QCheckBox(CFormHapticClass);
        checkBox_J4->setObjectName(QString::fromUtf8("checkBox_J4"));
        checkBox_J4->setGeometry(QRect(230, 510, 41, 20));
        label_13 = new QLabel(CFormHapticClass);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(50, 410, 61, 16));
        checkBox_referCoord = new QCheckBox(CFormHapticClass);
        checkBox_referCoord->setObjectName(QString::fromUtf8("checkBox_referCoord"));
        checkBox_referCoord->setGeometry(QRect(230, 470, 78, 20));
        layoutWidget_3 = new QWidget(CFormHapticClass);
        layoutWidget_3->setObjectName(QString::fromUtf8("layoutWidget_3"));
        layoutWidget_3->setGeometry(QRect(10, 20, 411, 26));
        horizontalLayout = new QHBoxLayout(layoutWidget_3);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget_3);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_Name = new QLineEdit(layoutWidget_3);
        lineEdit_Name->setObjectName(QString::fromUtf8("lineEdit_Name"));
        lineEdit_Name->setReadOnly(true);

        horizontalLayout->addWidget(lineEdit_Name);

        pushBt_parameters = new QPushButton(layoutWidget_3);
        pushBt_parameters->setObjectName(QString::fromUtf8("pushBt_parameters"));

        horizontalLayout->addWidget(pushBt_parameters);

        label_2 = new QLabel(CFormHapticClass);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(11, 110, 105, 20));
        QFont font2;
        font2.setPointSize(11);
        font2.setBold(true);
        label_2->setFont(font2);
        line = new QFrame(CFormHapticClass);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(0, 100, 431, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        comboBox_whichCoord = new QComboBox(CFormHapticClass);
        comboBox_whichCoord->setObjectName(QString::fromUtf8("comboBox_whichCoord"));
        comboBox_whichCoord->setGeometry(QRect(310, 70, 111, 22));
        line_2 = new QFrame(CFormHapticClass);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(0, 390, 431, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        checkBox_none = new QCheckBox(CFormHapticClass);
        checkBox_none->setObjectName(QString::fromUtf8("checkBox_none"));
        checkBox_none->setGeometry(QRect(230, 430, 78, 20));
        radioBt_flank = new QRadioButton(CFormHapticClass);
        radioBt_flank->setObjectName(QString::fromUtf8("radioBt_flank"));
        radioBt_flank->setGeometry(QRect(50, 480, 81, 20));
        layoutWidget_4 = new QWidget(CFormHapticClass);
        layoutWidget_4->setObjectName(QString::fromUtf8("layoutWidget_4"));
        layoutWidget_4->setGeometry(QRect(10, 140, 411, 89));
        verticalLayout = new QVBoxLayout(layoutWidget_4);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(layoutWidget_4);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setFont(font);

        horizontalLayout_2->addWidget(label_3);

        comboBox_toolCoord = new QComboBox(layoutWidget_4);
        comboBox_toolCoord->setObjectName(QString::fromUtf8("comboBox_toolCoord"));

        horizontalLayout_2->addWidget(comboBox_toolCoord);

        label_4 = new QLabel(layoutWidget_4);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setFont(font);

        horizontalLayout_2->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout_2);

        comboBox_toolCoordUnit = new QComboBox(layoutWidget_4);
        comboBox_toolCoordUnit->setObjectName(QString::fromUtf8("comboBox_toolCoordUnit"));

        verticalLayout->addWidget(comboBox_toolCoordUnit);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lineEdit_T2F1 = new QLineEdit(layoutWidget_4);
        lineEdit_T2F1->setObjectName(QString::fromUtf8("lineEdit_T2F1"));
        QPalette palette12;
        palette12.setBrush(QPalette::Active, QPalette::Base, brush);
        palette12.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette12.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F1->setPalette(palette12);
        lineEdit_T2F1->setFont(font1);
        lineEdit_T2F1->setAutoFillBackground(true);

        horizontalLayout_3->addWidget(lineEdit_T2F1);

        lineEdit_T2F2 = new QLineEdit(layoutWidget_4);
        lineEdit_T2F2->setObjectName(QString::fromUtf8("lineEdit_T2F2"));
        QPalette palette13;
        palette13.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette13.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette13.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F2->setPalette(palette13);
        lineEdit_T2F2->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F2);

        lineEdit_T2F3 = new QLineEdit(layoutWidget_4);
        lineEdit_T2F3->setObjectName(QString::fromUtf8("lineEdit_T2F3"));
        QPalette palette14;
        palette14.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette14.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette14.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F3->setPalette(palette14);
        lineEdit_T2F3->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F3);

        lineEdit_T2F4 = new QLineEdit(layoutWidget_4);
        lineEdit_T2F4->setObjectName(QString::fromUtf8("lineEdit_T2F4"));
        QPalette palette15;
        palette15.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette15.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette15.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F4->setPalette(palette15);
        lineEdit_T2F4->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F4);

        lineEdit_T2F5 = new QLineEdit(layoutWidget_4);
        lineEdit_T2F5->setObjectName(QString::fromUtf8("lineEdit_T2F5"));
        QPalette palette16;
        palette16.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette16.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette16.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F5->setPalette(palette16);
        lineEdit_T2F5->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F5);

        lineEdit_T2F6 = new QLineEdit(layoutWidget_4);
        lineEdit_T2F6->setObjectName(QString::fromUtf8("lineEdit_T2F6"));
        QPalette palette17;
        palette17.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette17.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette17.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F6->setPalette(palette17);
        lineEdit_T2F6->setFont(font1);

        horizontalLayout_3->addWidget(lineEdit_T2F6);


        verticalLayout->addLayout(horizontalLayout_3);

        radioBt_currentTool = new QRadioButton(CFormHapticClass);
        radioBt_currentTool->setObjectName(QString::fromUtf8("radioBt_currentTool"));
        radioBt_currentTool->setGeometry(QRect(50, 500, 94, 20));
        checkBox_robotFlank = new QCheckBox(CFormHapticClass);
        checkBox_robotFlank->setObjectName(QString::fromUtf8("checkBox_robotFlank"));
        checkBox_robotFlank->setGeometry(QRect(320, 470, 78, 20));
        line_5 = new QFrame(CFormHapticClass);
        line_5->setObjectName(QString::fromUtf8("line_5"));
        line_5->setGeometry(QRect(0, 50, 431, 16));
        line_5->setFrameShape(QFrame::HLine);
        line_5->setFrameShadow(QFrame::Sunken);
        pushBt_connect = new QPushButton(CFormHapticClass);
        pushBt_connect->setObjectName(QString::fromUtf8("pushBt_connect"));
        pushBt_connect->setGeometry(QRect(20, 70, 75, 24));
        pushBt_disconnect = new QPushButton(CFormHapticClass);
        pushBt_disconnect->setObjectName(QString::fromUtf8("pushBt_disconnect"));
        pushBt_disconnect->setGeometry(QRect(110, 70, 75, 24));
        line_6 = new QFrame(CFormHapticClass);
        line_6->setObjectName(QString::fromUtf8("line_6"));
        line_6->setGeometry(QRect(200, 60, 20, 41));
        line_6->setFrameShape(QFrame::VLine);
        line_6->setFrameShadow(QFrame::Sunken);
        label_15 = new QLabel(CFormHapticClass);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setGeometry(QRect(230, 70, 71, 20));
        line_3 = new QFrame(CFormHapticClass);
        line_3->setObjectName(QString::fromUtf8("line_3"));
        line_3->setGeometry(QRect(0, 530, 431, 16));
        line_3->setFrameShape(QFrame::HLine);
        line_3->setFrameShadow(QFrame::Sunken);
        groupBox = new QGroupBox(CFormHapticClass);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        groupBox->setGeometry(QRect(10, 540, 411, 311));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        verticalLayout_6 = new QVBoxLayout();
        verticalLayout_6->setSpacing(6);
        verticalLayout_6->setObjectName(QString::fromUtf8("verticalLayout_6"));
        groupBox_2 = new QGroupBox(groupBox);
        groupBox_2->setObjectName(QString::fromUtf8("groupBox_2"));
        verticalLayout_4 = new QVBoxLayout(groupBox_2);
        verticalLayout_4->setSpacing(6);
        verticalLayout_4->setContentsMargins(11, 11, 11, 11);
        verticalLayout_4->setObjectName(QString::fromUtf8("verticalLayout_4"));
        radioBt_keepForce_none = new QRadioButton(groupBox_2);
        radioBt_keepForce_none->setObjectName(QString::fromUtf8("radioBt_keepForce_none"));

        verticalLayout_4->addWidget(radioBt_keepForce_none);

        radioBt_keepForce_cone = new QRadioButton(groupBox_2);
        radioBt_keepForce_cone->setObjectName(QString::fromUtf8("radioBt_keepForce_cone"));

        verticalLayout_4->addWidget(radioBt_keepForce_cone);

        radioBt_keepForce_paraboloid = new QRadioButton(groupBox_2);
        radioBt_keepForce_paraboloid->setObjectName(QString::fromUtf8("radioBt_keepForce_paraboloid"));

        verticalLayout_4->addWidget(radioBt_keepForce_paraboloid);


        verticalLayout_6->addWidget(groupBox_2);

        verticalLayout_5 = new QVBoxLayout();
        verticalLayout_5->setSpacing(6);
        verticalLayout_5->setObjectName(QString::fromUtf8("verticalLayout_5"));
        checkBox = new QCheckBox(groupBox);
        checkBox->setObjectName(QString::fromUtf8("checkBox"));

        verticalLayout_5->addWidget(checkBox);

        checkBox_2 = new QCheckBox(groupBox);
        checkBox_2->setObjectName(QString::fromUtf8("checkBox_2"));

        verticalLayout_5->addWidget(checkBox_2);

        checkBox_3 = new QCheckBox(groupBox);
        checkBox_3->setObjectName(QString::fromUtf8("checkBox_3"));

        verticalLayout_5->addWidget(checkBox_3);

        checkBox_4 = new QCheckBox(groupBox);
        checkBox_4->setObjectName(QString::fromUtf8("checkBox_4"));

        verticalLayout_5->addWidget(checkBox_4);

        checkBox_5 = new QCheckBox(groupBox);
        checkBox_5->setObjectName(QString::fromUtf8("checkBox_5"));

        verticalLayout_5->addWidget(checkBox_5);


        verticalLayout_6->addLayout(verticalLayout_5);


        gridLayout->addLayout(verticalLayout_6, 0, 0, 5, 1);

        comboBox_force = new QComboBox(groupBox);
        comboBox_force->setObjectName(QString::fromUtf8("comboBox_force"));

        gridLayout->addWidget(comboBox_force, 1, 2, 1, 3);

        label_8 = new QLabel(groupBox);
        label_8->setObjectName(QString::fromUtf8("label_8"));

        gridLayout->addWidget(label_8, 2, 1, 1, 1);

        lineEdit_Force_x = new QLineEdit(groupBox);
        lineEdit_Force_x->setObjectName(QString::fromUtf8("lineEdit_Force_x"));
        QPalette palette18;
        palette18.setBrush(QPalette::Active, QPalette::Base, brush);
        palette18.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette18.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Force_x->setPalette(palette18);
        lineEdit_Force_x->setFont(font1);
        lineEdit_Force_x->setAutoFillBackground(false);

        gridLayout->addWidget(lineEdit_Force_x, 2, 2, 1, 1);

        label_12 = new QLabel(groupBox);
        label_12->setObjectName(QString::fromUtf8("label_12"));

        gridLayout->addWidget(label_12, 2, 3, 1, 1);

        lineEdit_Torque_x = new QLineEdit(groupBox);
        lineEdit_Torque_x->setObjectName(QString::fromUtf8("lineEdit_Torque_x"));
        QPalette palette19;
        palette19.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette19.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette19.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Torque_x->setPalette(palette19);
        lineEdit_Torque_x->setFont(font1);

        gridLayout->addWidget(lineEdit_Torque_x, 2, 4, 1, 1);

        label_9 = new QLabel(groupBox);
        label_9->setObjectName(QString::fromUtf8("label_9"));

        gridLayout->addWidget(label_9, 3, 1, 1, 1);

        lineEdit_Force_y = new QLineEdit(groupBox);
        lineEdit_Force_y->setObjectName(QString::fromUtf8("lineEdit_Force_y"));
        QPalette palette20;
        palette20.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette20.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette20.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Force_y->setPalette(palette20);
        lineEdit_Force_y->setFont(font1);

        gridLayout->addWidget(lineEdit_Force_y, 3, 2, 1, 1);

        label_16 = new QLabel(groupBox);
        label_16->setObjectName(QString::fromUtf8("label_16"));

        gridLayout->addWidget(label_16, 3, 3, 1, 1);

        lineEdit_Torque_y = new QLineEdit(groupBox);
        lineEdit_Torque_y->setObjectName(QString::fromUtf8("lineEdit_Torque_y"));
        QPalette palette21;
        palette21.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette21.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette21.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Torque_y->setPalette(palette21);
        lineEdit_Torque_y->setFont(font1);

        gridLayout->addWidget(lineEdit_Torque_y, 3, 4, 1, 1);

        label_10 = new QLabel(groupBox);
        label_10->setObjectName(QString::fromUtf8("label_10"));

        gridLayout->addWidget(label_10, 4, 1, 1, 1);

        lineEdit_Force_z = new QLineEdit(groupBox);
        lineEdit_Force_z->setObjectName(QString::fromUtf8("lineEdit_Force_z"));
        QPalette palette22;
        palette22.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette22.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette22.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Force_z->setPalette(palette22);
        lineEdit_Force_z->setFont(font1);

        gridLayout->addWidget(lineEdit_Force_z, 4, 2, 1, 1);

        label_11 = new QLabel(groupBox);
        label_11->setObjectName(QString::fromUtf8("label_11"));

        gridLayout->addWidget(label_11, 4, 3, 1, 1);

        lineEdit_Torque_z = new QLineEdit(groupBox);
        lineEdit_Torque_z->setObjectName(QString::fromUtf8("lineEdit_Torque_z"));
        QPalette palette23;
        palette23.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette23.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette23.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_Torque_z->setPalette(palette23);
        lineEdit_Torque_z->setFont(font1);

        gridLayout->addWidget(lineEdit_Torque_z, 4, 4, 1, 1);

        label_force_graph = new QLabel(groupBox);
        label_force_graph->setObjectName(QString::fromUtf8("label_force_graph"));

        gridLayout->addWidget(label_force_graph, 0, 2, 1, 3);


        retranslateUi(CFormHapticClass);
        QObject::connect(pushBt_connect, SIGNAL(clicked()), CFormHapticClass, SLOT(slotConnectHaptic()));
        QObject::connect(pushBt_disconnect, SIGNAL(clicked()), CFormHapticClass, SLOT(slotDisconnectHaptic()));
        QObject::connect(radioBt_keepForce_none, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotRadioKeepNone(bool)));
        QObject::connect(radioBt_keepForce_cone, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotRadioKeepCone(bool)));
        QObject::connect(radioBt_keepForce_paraboloid, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotRadioKeepParaboloid(bool)));
        QObject::connect(checkBox, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotCheckForceSencor(bool)));
        QObject::connect(checkBox_2, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotCheckForceRobotEnd(bool)));
        QObject::connect(checkBox_3, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotCheckForceObstacle(bool)));
        QObject::connect(checkBox_4, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotCheckForceResistanceEnd(bool)));
        QObject::connect(checkBox_5, SIGNAL(clicked(bool)), CFormHapticClass, SLOT(slotCheckForceResistanceLink(bool)));
        QObject::connect(comboBox_force, SIGNAL(currentIndexChanged(int)), CFormHapticClass, SLOT(slotComboForceSelect()));

        QMetaObject::connectSlotsByName(CFormHapticClass);
    } // setupUi

    void retranslateUi(QWidget *CFormHapticClass)
    {
        CFormHapticClass->setWindowTitle(QCoreApplication::translate("CFormHapticClass", "CFormHaptic", nullptr));
        checkBox_J2->setText(QCoreApplication::translate("CFormHapticClass", "2", nullptr));
        checkBox_J5->setText(QCoreApplication::translate("CFormHapticClass", "5", nullptr));
        radioBt_wrist->setText(QCoreApplication::translate("CFormHapticClass", "\346\230\276\347\244\272\350\205\225\345\205\263\350\212\202", nullptr));
        label_14->setText(QCoreApplication::translate("CFormHapticClass", "\346\230\276\347\244\272\345\235\220\346\240\207\347\263\273", nullptr));
        label_7->setText(QCoreApplication::translate("CFormHapticClass", "\345\267\245\345\205\267\345\235\220\346\240\207\347\263\273\347\233\270\345\257\271\344\272\216\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        checkBox_J6->setText(QCoreApplication::translate("CFormHapticClass", "6", nullptr));
        radioBt_no->setText(QCoreApplication::translate("CFormHapticClass", "\344\270\215\346\230\276\347\244\272", nullptr));
        checkBox_base->setText(QCoreApplication::translate("CFormHapticClass", "\345\237\272\345\272\247\357\274\2100\357\274\211", nullptr));
        checkBox_J3->setText(QCoreApplication::translate("CFormHapticClass", "3", nullptr));
        checkBox_J1->setText(QCoreApplication::translate("CFormHapticClass", "1", nullptr));
        checkBox_toolCoord->setText(QCoreApplication::translate("CFormHapticClass", "\345\267\245\345\205\267\345\235\220\346\240\207\347\263\273", nullptr));
        label_5->setText(QCoreApplication::translate("CFormHapticClass", "\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        label_6->setText(QCoreApplication::translate("CFormHapticClass", "\347\233\270\345\257\271\344\272\216\346\234\272\345\231\250\344\272\272\345\237\272\345\272\247", nullptr));
        checkBox_J4->setText(QCoreApplication::translate("CFormHapticClass", "4", nullptr));
        label_13->setText(QCoreApplication::translate("CFormHapticClass", "\345\267\245\344\275\234\347\251\272\351\227\264", nullptr));
        checkBox_referCoord->setText(QCoreApplication::translate("CFormHapticClass", "\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        label->setText(QCoreApplication::translate("CFormHapticClass", "\345\220\215\347\247\260\357\274\232", nullptr));
        pushBt_parameters->setText(QCoreApplication::translate("CFormHapticClass", "\345\217\202\346\225\260", nullptr));
        label_2->setText(QCoreApplication::translate("CFormHapticClass", "\347\233\264\350\247\222\345\235\220\346\240\207\347\263\273\346\211\213\345\212\250", nullptr));
        checkBox_none->setText(QCoreApplication::translate("CFormHapticClass", "\345\205\250\351\203\250/\346\227\240", nullptr));
        radioBt_flank->setText(QCoreApplication::translate("CFormHapticClass", "\346\230\276\347\244\272\346\263\225\345\205\260", nullptr));
        label_3->setText(QCoreApplication::translate("CFormHapticClass", "\345\267\245\345\205\267\345\235\220\346\240\207\347\263\273", nullptr));
        label_4->setText(QCoreApplication::translate("CFormHapticClass", "\347\233\270\345\257\271\344\272\216\346\234\272\345\231\250\344\272\272\346\263\225\345\205\260", nullptr));
        radioBt_currentTool->setText(QCoreApplication::translate("CFormHapticClass", "\346\230\276\347\244\272\345\275\223\345\211\215\345\267\245\345\205\267", nullptr));
        checkBox_robotFlank->setText(QCoreApplication::translate("CFormHapticClass", "\346\234\272\345\231\250\344\272\272\346\263\225\345\205\260", nullptr));
        pushBt_connect->setText(QCoreApplication::translate("CFormHapticClass", "\350\277\236\346\216\245", nullptr));
        pushBt_disconnect->setText(QCoreApplication::translate("CFormHapticClass", "\346\226\255\345\274\200", nullptr));
        label_15->setText(QCoreApplication::translate("CFormHapticClass", "\350\242\253\346\216\247\345\235\220\346\240\207\347\263\273\357\274\232", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormHapticClass", "\345\212\233\345\217\215\351\246\210", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("CFormHapticClass", "\345\207\271\351\231\267\344\277\235\346\214\201\345\212\233", nullptr));
        radioBt_keepForce_none->setText(QCoreApplication::translate("CFormHapticClass", "\346\227\240", nullptr));
        radioBt_keepForce_cone->setText(QCoreApplication::translate("CFormHapticClass", "\351\224\245\345\275\242\345\207\271\351\231\267", nullptr));
        radioBt_keepForce_paraboloid->setText(QCoreApplication::translate("CFormHapticClass", "\346\212\233\347\211\251\351\235\242\345\207\271\351\231\267", nullptr));
        checkBox->setText(QCoreApplication::translate("CFormHapticClass", "\346\234\253\347\253\257\345\256\236\351\231\205\344\274\240\346\204\237\345\212\233", nullptr));
        checkBox_2->setText(QCoreApplication::translate("CFormHapticClass", "\346\234\253\347\253\257\350\276\223\345\207\272\345\212\233", nullptr));
        checkBox_3->setText(QCoreApplication::translate("CFormHapticClass", "\351\232\234\347\242\215\345\212\277\345\234\272\345\212\233", nullptr));
        checkBox_4->setText(QCoreApplication::translate("CFormHapticClass", "\346\234\253\347\253\257\347\216\257\345\242\203\351\230\273\345\212\233", nullptr));
        checkBox_5->setText(QCoreApplication::translate("CFormHapticClass", "\350\207\202\346\235\206\347\216\257\345\242\203\351\230\273\345\212\233", nullptr));
        label_8->setText(QCoreApplication::translate("CFormHapticClass", "Fx(N)\357\274\232", nullptr));
        label_12->setText(QCoreApplication::translate("CFormHapticClass", "Tx(Nm)\357\274\232", nullptr));
        label_9->setText(QCoreApplication::translate("CFormHapticClass", "Fy(N)\357\274\232", nullptr));
        label_16->setText(QCoreApplication::translate("CFormHapticClass", "Ty(Nm)\357\274\232", nullptr));
        label_10->setText(QCoreApplication::translate("CFormHapticClass", "Fz(N)\357\274\232", nullptr));
        label_11->setText(QCoreApplication::translate("CFormHapticClass", "Tz(Nm)\357\274\232", nullptr));
        label_force_graph->setText(QCoreApplication::translate("CFormHapticClass", "TextLabel", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormHapticClass: public Ui_CFormHapticClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMHAPTIC_H
