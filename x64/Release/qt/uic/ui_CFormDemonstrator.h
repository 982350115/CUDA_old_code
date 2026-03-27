/********************************************************************************
** Form generated from reading UI file 'CFormDemonstrator.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMDEMONSTRATOR_H
#define UI_CFORMDEMONSTRATOR_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDial>
#include <QtWidgets/QFrame>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QScrollBar>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormDemonstratorClass
{
public:
    QFrame *line;
    QLabel *label_2;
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
    QFrame *line_2;
    QComboBox *comboBox_whichCoord;
    QLabel *label_8;
    QLabel *label_9;
    QRadioButton *radioBt_move_x;
    QLabel *label_10;
    QLabel *label_11;
    QLabel *label_12;
    QRadioButton *radioBt_move_y;
    QRadioButton *radioBt_move_z;
    QRadioButton *radioBt_move_rx;
    QRadioButton *radioBt_move_ry;
    QRadioButton *radioBt_move_rz;
    QFrame *line_3;
    QLabel *label_13;
    QFrame *line_4;
    QLabel *label_14;
    QRadioButton *radioBt_no;
    QRadioButton *radioBt_wrist;
    QRadioButton *radioBt_flank;
    QRadioButton *radioBt_currentTool;
    QCheckBox *checkBox_none;
    QCheckBox *checkBox_base;
    QCheckBox *checkBox_toolCoord;
    QCheckBox *checkBox_referCoord;
    QCheckBox *checkBox_robotFlank;
    QCheckBox *checkBox_J1;
    QCheckBox *checkBox_J2;
    QCheckBox *checkBox_J3;
    QCheckBox *checkBox_J6;
    QCheckBox *checkBox_J5;
    QCheckBox *checkBox_J4;
    QFrame *line_5;
    QDial *dial_move;
    QLabel *label_15;
    QPushButton *pushBt_backToZero;
    QLabel *label_16;
    QLabel *label_17;
    QLabel *label_18;
    QLabel *label_19;
    QLabel *label_20;
    QLabel *label_21;
    QWidget *layoutWidget1;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_Name;
    QPushButton *pushBt_parameters;
    QLineEdit *lineEdit_J1;
    QLineEdit *lineEdit_J2;
    QLineEdit *lineEdit_J3;
    QLineEdit *lineEdit_J4;
    QLineEdit *lineEdit_J5;
    QLineEdit *lineEdit_J6;
    QLabel *label_J1_min;
    QLabel *label_J2_min;
    QLabel *label_J3_min;
    QLabel *label_J4_min;
    QLabel *label_J5_min;
    QLabel *label_J6_min;
    QLabel *label_J6_max;
    QLabel *label_J4_max;
    QLabel *label_J1_max;
    QLabel *label_J2_max;
    QLabel *label_J3_max;
    QLabel *label_J5_max;
    QScrollBar *HScrollBar_J1;
    QScrollBar *HScrollBar_J2;
    QScrollBar *HScrollBar_J3;
    QScrollBar *HScrollBar_J4;
    QScrollBar *HScrollBar_J5;
    QScrollBar *HScrollBar_J6;
    QWidget *layoutWidget2;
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
    QButtonGroup *buttonGroup_space;
    QButtonGroup *buttonGroup_move;

    void setupUi(QWidget *CFormDemonstratorClass)
    {
        if (CFormDemonstratorClass->objectName().isEmpty())
            CFormDemonstratorClass->setObjectName(QString::fromUtf8("CFormDemonstratorClass"));
        CFormDemonstratorClass->resize(455, 719);
        QFont font;
        font.setPointSize(9);
        CFormDemonstratorClass->setFont(font);
        line = new QFrame(CFormDemonstratorClass);
        line->setObjectName(QString::fromUtf8("line"));
        line->setGeometry(QRect(10, 50, 431, 16));
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        label_2 = new QLabel(CFormDemonstratorClass);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(21, 60, 105, 20));
        QFont font1;
        font1.setPointSize(11);
        font1.setBold(true);
        label_2->setFont(font1);
        layoutWidget = new QWidget(CFormDemonstratorClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(20, 180, 411, 83));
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
        QFont font2;
        font2.setPointSize(10);
        label_5->setFont(font2);

        horizontalLayout_4->addWidget(label_5);

        comboBox_referCoord = new QComboBox(layoutWidget);
        comboBox_referCoord->setObjectName(QString::fromUtf8("comboBox_referCoord"));

        horizontalLayout_4->addWidget(comboBox_referCoord);

        label_6 = new QLabel(layoutWidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));
        label_6->setFont(font2);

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
        lineEdit_R2B1->setPalette(palette);
        QFont font3;
        font3.setPointSize(9);
        font3.setBold(true);
        lineEdit_R2B1->setFont(font3);
        lineEdit_R2B1->setAutoFillBackground(false);

        horizontalLayout_5->addWidget(lineEdit_R2B1);

        lineEdit_R2B2 = new QLineEdit(layoutWidget);
        lineEdit_R2B2->setObjectName(QString::fromUtf8("lineEdit_R2B2"));
        QPalette palette1;
        QBrush brush3(QColor(255, 170, 127, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B2->setPalette(palette1);
        lineEdit_R2B2->setFont(font3);

        horizontalLayout_5->addWidget(lineEdit_R2B2);

        lineEdit_R2B3 = new QLineEdit(layoutWidget);
        lineEdit_R2B3->setObjectName(QString::fromUtf8("lineEdit_R2B3"));
        QPalette palette2;
        QBrush brush4(QColor(255, 255, 0, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B3->setPalette(palette2);
        lineEdit_R2B3->setFont(font3);

        horizontalLayout_5->addWidget(lineEdit_R2B3);

        lineEdit_R2B4 = new QLineEdit(layoutWidget);
        lineEdit_R2B4->setObjectName(QString::fromUtf8("lineEdit_R2B4"));
        QPalette palette3;
        QBrush brush5(QColor(170, 255, 0, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette3.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B4->setPalette(palette3);
        lineEdit_R2B4->setFont(font3);

        horizontalLayout_5->addWidget(lineEdit_R2B4);

        lineEdit_R2B5 = new QLineEdit(layoutWidget);
        lineEdit_R2B5->setObjectName(QString::fromUtf8("lineEdit_R2B5"));
        QPalette palette4;
        QBrush brush6(QColor(170, 255, 255, 255));
        brush6.setStyle(Qt::SolidPattern);
        palette4.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette4.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B5->setPalette(palette4);
        lineEdit_R2B5->setFont(font3);

        horizontalLayout_5->addWidget(lineEdit_R2B5);

        lineEdit_R2B6 = new QLineEdit(layoutWidget);
        lineEdit_R2B6->setObjectName(QString::fromUtf8("lineEdit_R2B6"));
        QPalette palette5;
        QBrush brush7(QColor(170, 170, 255, 255));
        brush7.setStyle(Qt::SolidPattern);
        palette5.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette5.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2B6->setPalette(palette5);
        lineEdit_R2B6->setFont(font3);

        horizontalLayout_5->addWidget(lineEdit_R2B6);


        verticalLayout_2->addLayout(horizontalLayout_5);

        layoutWidget_2 = new QWidget(CFormDemonstratorClass);
        layoutWidget_2->setObjectName(QString::fromUtf8("layoutWidget_2"));
        layoutWidget_2->setGeometry(QRect(20, 260, 411, 80));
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
        label_7->setFont(font2);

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
        lineEdit_T2B1->setFont(font3);
        lineEdit_T2B1->setAutoFillBackground(false);

        horizontalLayout_7->addWidget(lineEdit_T2B1);

        lineEdit_T2B2 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B2->setObjectName(QString::fromUtf8("lineEdit_T2B2"));
        QPalette palette7;
        palette7.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette7.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette7.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B2->setPalette(palette7);
        lineEdit_T2B2->setFont(font3);

        horizontalLayout_7->addWidget(lineEdit_T2B2);

        lineEdit_T2B3 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B3->setObjectName(QString::fromUtf8("lineEdit_T2B3"));
        QPalette palette8;
        palette8.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette8.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette8.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B3->setPalette(palette8);
        lineEdit_T2B3->setFont(font3);

        horizontalLayout_7->addWidget(lineEdit_T2B3);

        lineEdit_T2B4 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B4->setObjectName(QString::fromUtf8("lineEdit_T2B4"));
        QPalette palette9;
        palette9.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette9.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette9.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B4->setPalette(palette9);
        lineEdit_T2B4->setFont(font3);

        horizontalLayout_7->addWidget(lineEdit_T2B4);

        lineEdit_T2B5 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B5->setObjectName(QString::fromUtf8("lineEdit_T2B5"));
        QPalette palette10;
        palette10.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette10.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette10.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B5->setPalette(palette10);
        lineEdit_T2B5->setFont(font3);

        horizontalLayout_7->addWidget(lineEdit_T2B5);

        lineEdit_T2B6 = new QLineEdit(layoutWidget_2);
        lineEdit_T2B6->setObjectName(QString::fromUtf8("lineEdit_T2B6"));
        QPalette palette11;
        palette11.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette11.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette11.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2B6->setPalette(palette11);
        lineEdit_T2B6->setFont(font3);

        horizontalLayout_7->addWidget(lineEdit_T2B6);


        verticalLayout_3->addLayout(horizontalLayout_7);

        line_2 = new QFrame(CFormDemonstratorClass);
        line_2->setObjectName(QString::fromUtf8("line_2"));
        line_2->setGeometry(QRect(10, 340, 431, 16));
        line_2->setFrameShape(QFrame::HLine);
        line_2->setFrameShadow(QFrame::Sunken);
        comboBox_whichCoord = new QComboBox(CFormDemonstratorClass);
        comboBox_whichCoord->setObjectName(QString::fromUtf8("comboBox_whichCoord"));
        comboBox_whichCoord->setGeometry(QRect(20, 350, 121, 22));
        label_8 = new QLabel(CFormDemonstratorClass);
        label_8->setObjectName(QString::fromUtf8("label_8"));
        label_8->setGeometry(QRect(20, 400, 31, 16));
        label_9 = new QLabel(CFormDemonstratorClass);
        label_9->setObjectName(QString::fromUtf8("label_9"));
        label_9->setGeometry(QRect(20, 420, 31, 16));
        radioBt_move_x = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_move = new QButtonGroup(CFormDemonstratorClass);
        buttonGroup_move->setObjectName(QString::fromUtf8("buttonGroup_move"));
        buttonGroup_move->addButton(radioBt_move_x);
        radioBt_move_x->setObjectName(QString::fromUtf8("radioBt_move_x"));
        radioBt_move_x->setGeometry(QRect(60, 400, 16, 20));
        label_10 = new QLabel(CFormDemonstratorClass);
        label_10->setObjectName(QString::fromUtf8("label_10"));
        label_10->setGeometry(QRect(60, 380, 16, 16));
        label_11 = new QLabel(CFormDemonstratorClass);
        label_11->setObjectName(QString::fromUtf8("label_11"));
        label_11->setGeometry(QRect(90, 380, 16, 16));
        label_12 = new QLabel(CFormDemonstratorClass);
        label_12->setObjectName(QString::fromUtf8("label_12"));
        label_12->setGeometry(QRect(120, 380, 16, 16));
        radioBt_move_y = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_move->addButton(radioBt_move_y);
        radioBt_move_y->setObjectName(QString::fromUtf8("radioBt_move_y"));
        radioBt_move_y->setGeometry(QRect(90, 400, 16, 20));
        radioBt_move_z = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_move->addButton(radioBt_move_z);
        radioBt_move_z->setObjectName(QString::fromUtf8("radioBt_move_z"));
        radioBt_move_z->setGeometry(QRect(120, 400, 16, 20));
        radioBt_move_rx = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_move->addButton(radioBt_move_rx);
        radioBt_move_rx->setObjectName(QString::fromUtf8("radioBt_move_rx"));
        radioBt_move_rx->setGeometry(QRect(60, 420, 16, 20));
        radioBt_move_ry = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_move->addButton(radioBt_move_ry);
        radioBt_move_ry->setObjectName(QString::fromUtf8("radioBt_move_ry"));
        radioBt_move_ry->setGeometry(QRect(90, 420, 16, 20));
        radioBt_move_rz = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_move->addButton(radioBt_move_rz);
        radioBt_move_rz->setObjectName(QString::fromUtf8("radioBt_move_rz"));
        radioBt_move_rz->setGeometry(QRect(120, 420, 16, 20));
        line_3 = new QFrame(CFormDemonstratorClass);
        line_3->setObjectName(QString::fromUtf8("line_3"));
        line_3->setGeometry(QRect(140, 350, 20, 161));
        line_3->setFrameShape(QFrame::VLine);
        line_3->setFrameShadow(QFrame::Sunken);
        label_13 = new QLabel(CFormDemonstratorClass);
        label_13->setObjectName(QString::fromUtf8("label_13"));
        label_13->setGeometry(QRect(170, 350, 61, 16));
        line_4 = new QFrame(CFormDemonstratorClass);
        line_4->setObjectName(QString::fromUtf8("line_4"));
        line_4->setGeometry(QRect(260, 350, 20, 161));
        line_4->setFrameShape(QFrame::VLine);
        line_4->setFrameShadow(QFrame::Sunken);
        label_14 = new QLabel(CFormDemonstratorClass);
        label_14->setObjectName(QString::fromUtf8("label_14"));
        label_14->setGeometry(QRect(280, 350, 61, 16));
        radioBt_no = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_space = new QButtonGroup(CFormDemonstratorClass);
        buttonGroup_space->setObjectName(QString::fromUtf8("buttonGroup_space"));
        buttonGroup_space->addButton(radioBt_no);
        radioBt_no->setObjectName(QString::fromUtf8("radioBt_no"));
        radioBt_no->setGeometry(QRect(170, 370, 94, 20));
        radioBt_wrist = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_space->addButton(radioBt_wrist);
        radioBt_wrist->setObjectName(QString::fromUtf8("radioBt_wrist"));
        radioBt_wrist->setGeometry(QRect(170, 390, 94, 20));
        radioBt_flank = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_space->addButton(radioBt_flank);
        radioBt_flank->setObjectName(QString::fromUtf8("radioBt_flank"));
        radioBt_flank->setGeometry(QRect(170, 410, 81, 20));
        radioBt_currentTool = new QRadioButton(CFormDemonstratorClass);
        buttonGroup_space->addButton(radioBt_currentTool);
        radioBt_currentTool->setObjectName(QString::fromUtf8("radioBt_currentTool"));
        radioBt_currentTool->setGeometry(QRect(170, 430, 94, 20));
        checkBox_none = new QCheckBox(CFormDemonstratorClass);
        checkBox_none->setObjectName(QString::fromUtf8("checkBox_none"));
        checkBox_none->setGeometry(QRect(280, 370, 78, 20));
        checkBox_base = new QCheckBox(CFormDemonstratorClass);
        checkBox_base->setObjectName(QString::fromUtf8("checkBox_base"));
        checkBox_base->setGeometry(QRect(370, 370, 78, 20));
        checkBox_toolCoord = new QCheckBox(CFormDemonstratorClass);
        checkBox_toolCoord->setObjectName(QString::fromUtf8("checkBox_toolCoord"));
        checkBox_toolCoord->setGeometry(QRect(280, 390, 78, 20));
        checkBox_referCoord = new QCheckBox(CFormDemonstratorClass);
        checkBox_referCoord->setObjectName(QString::fromUtf8("checkBox_referCoord"));
        checkBox_referCoord->setGeometry(QRect(280, 410, 78, 20));
        checkBox_robotFlank = new QCheckBox(CFormDemonstratorClass);
        checkBox_robotFlank->setObjectName(QString::fromUtf8("checkBox_robotFlank"));
        checkBox_robotFlank->setGeometry(QRect(370, 410, 78, 20));
        checkBox_J1 = new QCheckBox(CFormDemonstratorClass);
        checkBox_J1->setObjectName(QString::fromUtf8("checkBox_J1"));
        checkBox_J1->setGeometry(QRect(280, 430, 41, 20));
        checkBox_J2 = new QCheckBox(CFormDemonstratorClass);
        checkBox_J2->setObjectName(QString::fromUtf8("checkBox_J2"));
        checkBox_J2->setGeometry(QRect(340, 430, 41, 20));
        checkBox_J3 = new QCheckBox(CFormDemonstratorClass);
        checkBox_J3->setObjectName(QString::fromUtf8("checkBox_J3"));
        checkBox_J3->setGeometry(QRect(400, 430, 41, 20));
        checkBox_J6 = new QCheckBox(CFormDemonstratorClass);
        checkBox_J6->setObjectName(QString::fromUtf8("checkBox_J6"));
        checkBox_J6->setGeometry(QRect(400, 450, 41, 20));
        checkBox_J5 = new QCheckBox(CFormDemonstratorClass);
        checkBox_J5->setObjectName(QString::fromUtf8("checkBox_J5"));
        checkBox_J5->setGeometry(QRect(340, 450, 41, 20));
        checkBox_J4 = new QCheckBox(CFormDemonstratorClass);
        checkBox_J4->setObjectName(QString::fromUtf8("checkBox_J4"));
        checkBox_J4->setGeometry(QRect(280, 450, 41, 20));
        line_5 = new QFrame(CFormDemonstratorClass);
        line_5->setObjectName(QString::fromUtf8("line_5"));
        line_5->setGeometry(QRect(20, 520, 421, 16));
        line_5->setFrameShape(QFrame::HLine);
        line_5->setFrameShadow(QFrame::Sunken);
        dial_move = new QDial(CFormDemonstratorClass);
        dial_move->setObjectName(QString::fromUtf8("dial_move"));
        dial_move->setGeometry(QRect(30, 440, 101, 91));
        label_15 = new QLabel(CFormDemonstratorClass);
        label_15->setObjectName(QString::fromUtf8("label_15"));
        label_15->setGeometry(QRect(30, 540, 105, 20));
        label_15->setFont(font1);
        pushBt_backToZero = new QPushButton(CFormDemonstratorClass);
        pushBt_backToZero->setObjectName(QString::fromUtf8("pushBt_backToZero"));
        pushBt_backToZero->setGeometry(QRect(350, 540, 75, 24));
        label_16 = new QLabel(CFormDemonstratorClass);
        label_16->setObjectName(QString::fromUtf8("label_16"));
        label_16->setGeometry(QRect(20, 570, 31, 16));
        label_17 = new QLabel(CFormDemonstratorClass);
        label_17->setObjectName(QString::fromUtf8("label_17"));
        label_17->setGeometry(QRect(20, 590, 31, 16));
        label_18 = new QLabel(CFormDemonstratorClass);
        label_18->setObjectName(QString::fromUtf8("label_18"));
        label_18->setGeometry(QRect(20, 610, 31, 16));
        label_19 = new QLabel(CFormDemonstratorClass);
        label_19->setObjectName(QString::fromUtf8("label_19"));
        label_19->setGeometry(QRect(20, 630, 31, 16));
        label_20 = new QLabel(CFormDemonstratorClass);
        label_20->setObjectName(QString::fromUtf8("label_20"));
        label_20->setGeometry(QRect(20, 650, 31, 16));
        label_21 = new QLabel(CFormDemonstratorClass);
        label_21->setObjectName(QString::fromUtf8("label_21"));
        label_21->setGeometry(QRect(20, 670, 31, 16));
        layoutWidget1 = new QWidget(CFormDemonstratorClass);
        layoutWidget1->setObjectName(QString::fromUtf8("layoutWidget1"));
        layoutWidget1->setGeometry(QRect(20, 20, 411, 26));
        horizontalLayout = new QHBoxLayout(layoutWidget1);
        horizontalLayout->setSpacing(6);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        label = new QLabel(layoutWidget1);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_Name = new QLineEdit(layoutWidget1);
        lineEdit_Name->setObjectName(QString::fromUtf8("lineEdit_Name"));
        lineEdit_Name->setReadOnly(true);

        horizontalLayout->addWidget(lineEdit_Name);

        pushBt_parameters = new QPushButton(layoutWidget1);
        pushBt_parameters->setObjectName(QString::fromUtf8("pushBt_parameters"));

        horizontalLayout->addWidget(pushBt_parameters);

        lineEdit_J1 = new QLineEdit(CFormDemonstratorClass);
        lineEdit_J1->setObjectName(QString::fromUtf8("lineEdit_J1"));
        lineEdit_J1->setGeometry(QRect(50, 570, 71, 20));
        lineEdit_J2 = new QLineEdit(CFormDemonstratorClass);
        lineEdit_J2->setObjectName(QString::fromUtf8("lineEdit_J2"));
        lineEdit_J2->setGeometry(QRect(50, 590, 71, 20));
        lineEdit_J3 = new QLineEdit(CFormDemonstratorClass);
        lineEdit_J3->setObjectName(QString::fromUtf8("lineEdit_J3"));
        lineEdit_J3->setGeometry(QRect(50, 610, 71, 20));
        lineEdit_J4 = new QLineEdit(CFormDemonstratorClass);
        lineEdit_J4->setObjectName(QString::fromUtf8("lineEdit_J4"));
        lineEdit_J4->setGeometry(QRect(50, 630, 71, 20));
        lineEdit_J5 = new QLineEdit(CFormDemonstratorClass);
        lineEdit_J5->setObjectName(QString::fromUtf8("lineEdit_J5"));
        lineEdit_J5->setGeometry(QRect(50, 650, 71, 20));
        lineEdit_J6 = new QLineEdit(CFormDemonstratorClass);
        lineEdit_J6->setObjectName(QString::fromUtf8("lineEdit_J6"));
        lineEdit_J6->setGeometry(QRect(50, 670, 71, 20));
        label_J1_min = new QLabel(CFormDemonstratorClass);
        label_J1_min->setObjectName(QString::fromUtf8("label_J1_min"));
        label_J1_min->setGeometry(QRect(130, 570, 54, 16));
        label_J2_min = new QLabel(CFormDemonstratorClass);
        label_J2_min->setObjectName(QString::fromUtf8("label_J2_min"));
        label_J2_min->setGeometry(QRect(130, 590, 54, 16));
        label_J3_min = new QLabel(CFormDemonstratorClass);
        label_J3_min->setObjectName(QString::fromUtf8("label_J3_min"));
        label_J3_min->setGeometry(QRect(130, 610, 54, 16));
        label_J4_min = new QLabel(CFormDemonstratorClass);
        label_J4_min->setObjectName(QString::fromUtf8("label_J4_min"));
        label_J4_min->setGeometry(QRect(130, 630, 54, 16));
        label_J5_min = new QLabel(CFormDemonstratorClass);
        label_J5_min->setObjectName(QString::fromUtf8("label_J5_min"));
        label_J5_min->setGeometry(QRect(130, 650, 54, 16));
        label_J6_min = new QLabel(CFormDemonstratorClass);
        label_J6_min->setObjectName(QString::fromUtf8("label_J6_min"));
        label_J6_min->setGeometry(QRect(130, 670, 54, 16));
        label_J6_max = new QLabel(CFormDemonstratorClass);
        label_J6_max->setObjectName(QString::fromUtf8("label_J6_max"));
        label_J6_max->setGeometry(QRect(390, 670, 54, 16));
        label_J4_max = new QLabel(CFormDemonstratorClass);
        label_J4_max->setObjectName(QString::fromUtf8("label_J4_max"));
        label_J4_max->setGeometry(QRect(390, 630, 54, 16));
        label_J1_max = new QLabel(CFormDemonstratorClass);
        label_J1_max->setObjectName(QString::fromUtf8("label_J1_max"));
        label_J1_max->setGeometry(QRect(390, 570, 54, 16));
        label_J2_max = new QLabel(CFormDemonstratorClass);
        label_J2_max->setObjectName(QString::fromUtf8("label_J2_max"));
        label_J2_max->setGeometry(QRect(390, 590, 54, 16));
        label_J3_max = new QLabel(CFormDemonstratorClass);
        label_J3_max->setObjectName(QString::fromUtf8("label_J3_max"));
        label_J3_max->setGeometry(QRect(390, 610, 54, 16));
        label_J5_max = new QLabel(CFormDemonstratorClass);
        label_J5_max->setObjectName(QString::fromUtf8("label_J5_max"));
        label_J5_max->setGeometry(QRect(390, 650, 54, 16));
        HScrollBar_J1 = new QScrollBar(CFormDemonstratorClass);
        HScrollBar_J1->setObjectName(QString::fromUtf8("HScrollBar_J1"));
        HScrollBar_J1->setGeometry(QRect(190, 570, 191, 16));
        HScrollBar_J1->setOrientation(Qt::Horizontal);
        HScrollBar_J2 = new QScrollBar(CFormDemonstratorClass);
        HScrollBar_J2->setObjectName(QString::fromUtf8("HScrollBar_J2"));
        HScrollBar_J2->setGeometry(QRect(190, 590, 191, 16));
        HScrollBar_J2->setOrientation(Qt::Horizontal);
        HScrollBar_J3 = new QScrollBar(CFormDemonstratorClass);
        HScrollBar_J3->setObjectName(QString::fromUtf8("HScrollBar_J3"));
        HScrollBar_J3->setGeometry(QRect(190, 610, 191, 16));
        HScrollBar_J3->setOrientation(Qt::Horizontal);
        HScrollBar_J4 = new QScrollBar(CFormDemonstratorClass);
        HScrollBar_J4->setObjectName(QString::fromUtf8("HScrollBar_J4"));
        HScrollBar_J4->setGeometry(QRect(190, 630, 191, 16));
        HScrollBar_J4->setOrientation(Qt::Horizontal);
        HScrollBar_J5 = new QScrollBar(CFormDemonstratorClass);
        HScrollBar_J5->setObjectName(QString::fromUtf8("HScrollBar_J5"));
        HScrollBar_J5->setGeometry(QRect(190, 650, 191, 16));
        HScrollBar_J5->setOrientation(Qt::Horizontal);
        HScrollBar_J6 = new QScrollBar(CFormDemonstratorClass);
        HScrollBar_J6->setObjectName(QString::fromUtf8("HScrollBar_J6"));
        HScrollBar_J6->setGeometry(QRect(190, 670, 191, 16));
        HScrollBar_J6->setOrientation(Qt::Horizontal);
        layoutWidget2 = new QWidget(CFormDemonstratorClass);
        layoutWidget2->setObjectName(QString::fromUtf8("layoutWidget2"));
        layoutWidget2->setGeometry(QRect(20, 90, 411, 83));
        verticalLayout = new QVBoxLayout(layoutWidget2);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout_2 = new QHBoxLayout();
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        label_3 = new QLabel(layoutWidget2);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setFont(font2);

        horizontalLayout_2->addWidget(label_3);

        comboBox_toolCoord = new QComboBox(layoutWidget2);
        comboBox_toolCoord->setObjectName(QString::fromUtf8("comboBox_toolCoord"));

        horizontalLayout_2->addWidget(comboBox_toolCoord);

        label_4 = new QLabel(layoutWidget2);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setFont(font2);

        horizontalLayout_2->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout_2);

        comboBox_toolCoordUnit = new QComboBox(layoutWidget2);
        comboBox_toolCoordUnit->setObjectName(QString::fromUtf8("comboBox_toolCoordUnit"));

        verticalLayout->addWidget(comboBox_toolCoordUnit);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        lineEdit_T2F1 = new QLineEdit(layoutWidget2);
        lineEdit_T2F1->setObjectName(QString::fromUtf8("lineEdit_T2F1"));
        QPalette palette12;
        palette12.setBrush(QPalette::Active, QPalette::Base, brush);
        palette12.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette12.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F1->setPalette(palette12);
        lineEdit_T2F1->setFont(font3);
        lineEdit_T2F1->setAutoFillBackground(true);

        horizontalLayout_3->addWidget(lineEdit_T2F1);

        lineEdit_T2F2 = new QLineEdit(layoutWidget2);
        lineEdit_T2F2->setObjectName(QString::fromUtf8("lineEdit_T2F2"));
        QPalette palette13;
        palette13.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette13.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette13.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F2->setPalette(palette13);
        lineEdit_T2F2->setFont(font3);

        horizontalLayout_3->addWidget(lineEdit_T2F2);

        lineEdit_T2F3 = new QLineEdit(layoutWidget2);
        lineEdit_T2F3->setObjectName(QString::fromUtf8("lineEdit_T2F3"));
        QPalette palette14;
        palette14.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette14.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette14.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F3->setPalette(palette14);
        lineEdit_T2F3->setFont(font3);

        horizontalLayout_3->addWidget(lineEdit_T2F3);

        lineEdit_T2F4 = new QLineEdit(layoutWidget2);
        lineEdit_T2F4->setObjectName(QString::fromUtf8("lineEdit_T2F4"));
        QPalette palette15;
        palette15.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette15.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette15.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F4->setPalette(palette15);
        lineEdit_T2F4->setFont(font3);

        horizontalLayout_3->addWidget(lineEdit_T2F4);

        lineEdit_T2F5 = new QLineEdit(layoutWidget2);
        lineEdit_T2F5->setObjectName(QString::fromUtf8("lineEdit_T2F5"));
        QPalette palette16;
        palette16.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette16.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette16.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F5->setPalette(palette16);
        lineEdit_T2F5->setFont(font3);

        horizontalLayout_3->addWidget(lineEdit_T2F5);

        lineEdit_T2F6 = new QLineEdit(layoutWidget2);
        lineEdit_T2F6->setObjectName(QString::fromUtf8("lineEdit_T2F6"));
        QPalette palette17;
        palette17.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette17.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette17.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_T2F6->setPalette(palette17);
        lineEdit_T2F6->setFont(font3);

        horizontalLayout_3->addWidget(lineEdit_T2F6);


        verticalLayout->addLayout(horizontalLayout_3);


        retranslateUi(CFormDemonstratorClass);
        QObject::connect(pushBt_parameters, SIGNAL(clicked()), CFormDemonstratorClass, SLOT(slotSetParameters()));
        QObject::connect(comboBox_toolCoord, SIGNAL(currentTextChanged(QString)), CFormDemonstratorClass, SLOT(slotChangeCoordTool2Flank(QString)));
        QObject::connect(comboBox_referCoord, SIGNAL(currentTextChanged(QString)), CFormDemonstratorClass, SLOT(slotChangeCoordRefer2Base(QString)));
        QObject::connect(comboBox_toolCoordUnit, SIGNAL(currentIndexChanged(int)), CFormDemonstratorClass, SLOT(slotChangeUnitTool2Flank(int)));
        QObject::connect(comboBox_referCoordUnit, SIGNAL(currentIndexChanged(int)), CFormDemonstratorClass, SLOT(slotChangeUnitRefer2Base(int)));
        QObject::connect(comboBox_toolAndReferCoordUnit, SIGNAL(currentIndexChanged(int)), CFormDemonstratorClass, SLOT(slotChangeUnitTool2Refer(int)));
        QObject::connect(comboBox_whichCoord, SIGNAL(currentIndexChanged(int)), CFormDemonstratorClass, SLOT(slotChangeWhichCoord(int)));
        QObject::connect(HScrollBar_J1, SIGNAL(actionTriggered(int)), CFormDemonstratorClass, SLOT(slotSliderMoveJ1(int)));
        QObject::connect(HScrollBar_J2, SIGNAL(actionTriggered(int)), CFormDemonstratorClass, SLOT(slotSliderMoveJ2(int)));
        QObject::connect(HScrollBar_J3, SIGNAL(actionTriggered(int)), CFormDemonstratorClass, SLOT(slotSliderMoveJ3(int)));
        QObject::connect(HScrollBar_J4, SIGNAL(actionTriggered(int)), CFormDemonstratorClass, SLOT(slotSliderMoveJ4(int)));
        QObject::connect(HScrollBar_J5, SIGNAL(actionTriggered(int)), CFormDemonstratorClass, SLOT(slotSliderMoveJ5(int)));
        QObject::connect(HScrollBar_J6, SIGNAL(actionTriggered(int)), CFormDemonstratorClass, SLOT(slotSliderMoveJ6(int)));
        QObject::connect(dial_move, SIGNAL(valueChanged(int)), CFormDemonstratorClass, SLOT(slotDialMove(int)));
        QObject::connect(checkBox_none, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordNone(bool)));
        QObject::connect(checkBox_base, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordBase(bool)));
        QObject::connect(checkBox_toolCoord, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordTool(bool)));
        QObject::connect(checkBox_referCoord, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordRefer(bool)));
        QObject::connect(checkBox_robotFlank, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordFlank(bool)));
        QObject::connect(checkBox_J1, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordJ1(bool)));
        QObject::connect(checkBox_J2, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordJ2(bool)));
        QObject::connect(checkBox_J3, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordJ3(bool)));
        QObject::connect(checkBox_J4, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordJ4(bool)));
        QObject::connect(checkBox_J5, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordJ5(bool)));
        QObject::connect(checkBox_J6, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotCoordJ6(bool)));
        QObject::connect(pushBt_backToZero, SIGNAL(clicked()), CFormDemonstratorClass, SLOT(slotMoveBack()));
        QObject::connect(radioBt_move_x, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotRadioX(bool)));
        QObject::connect(radioBt_move_y, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotRadioY(bool)));
        QObject::connect(radioBt_move_z, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotRadioZ(bool)));
        QObject::connect(radioBt_move_rx, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotRadioRX(bool)));
        QObject::connect(radioBt_move_ry, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotRadioRY(bool)));
        QObject::connect(radioBt_move_rz, SIGNAL(clicked(bool)), CFormDemonstratorClass, SLOT(slotRadioRZ(bool)));
        QObject::connect(comboBox_whichCoord, SIGNAL(currentIndexChanged(int)), CFormDemonstratorClass, SLOT(slotReferenceFrame(int)));
        QObject::connect(dial_move, SIGNAL(sliderPressed()), CFormDemonstratorClass, SLOT(slotDialPressed()));
        QObject::connect(dial_move, SIGNAL(sliderReleased()), CFormDemonstratorClass, SLOT(slotDialReleased()));

        QMetaObject::connectSlotsByName(CFormDemonstratorClass);
    } // setupUi

    void retranslateUi(QWidget *CFormDemonstratorClass)
    {
        CFormDemonstratorClass->setWindowTitle(QCoreApplication::translate("CFormDemonstratorClass", "CFormDemonstrator", nullptr));
        label_2->setText(QCoreApplication::translate("CFormDemonstratorClass", "\347\233\264\350\247\222\345\235\220\346\240\207\347\263\273\346\211\213\345\212\250", nullptr));
        label_5->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        label_6->setText(QCoreApplication::translate("CFormDemonstratorClass", "\347\233\270\345\257\271\344\272\216\346\234\272\345\231\250\344\272\272\345\237\272\345\272\247", nullptr));
        label_7->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\267\245\345\205\267\345\235\220\346\240\207\347\263\273\347\233\270\345\257\271\344\272\216\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        label_8->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\271\263\347\247\273", nullptr));
        label_9->setText(QCoreApplication::translate("CFormDemonstratorClass", "\346\227\213\350\275\254", nullptr));
        radioBt_move_x->setText(QString());
        label_10->setText(QCoreApplication::translate("CFormDemonstratorClass", "X", nullptr));
        label_11->setText(QCoreApplication::translate("CFormDemonstratorClass", "Y", nullptr));
        label_12->setText(QCoreApplication::translate("CFormDemonstratorClass", "Z", nullptr));
        radioBt_move_y->setText(QString());
        radioBt_move_z->setText(QString());
        radioBt_move_rx->setText(QString());
        radioBt_move_ry->setText(QString());
        radioBt_move_rz->setText(QString());
        label_13->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\267\245\344\275\234\347\251\272\351\227\264", nullptr));
        label_14->setText(QCoreApplication::translate("CFormDemonstratorClass", "\346\230\276\347\244\272\345\235\220\346\240\207\347\263\273", nullptr));
        radioBt_no->setText(QCoreApplication::translate("CFormDemonstratorClass", "\344\270\215\346\230\276\347\244\272", nullptr));
        radioBt_wrist->setText(QCoreApplication::translate("CFormDemonstratorClass", "\346\230\276\347\244\272\350\205\225\345\205\263\350\212\202", nullptr));
        radioBt_flank->setText(QCoreApplication::translate("CFormDemonstratorClass", "\346\230\276\347\244\272\346\263\225\345\205\260", nullptr));
        radioBt_currentTool->setText(QCoreApplication::translate("CFormDemonstratorClass", "\346\230\276\347\244\272\345\275\223\345\211\215\345\267\245\345\205\267", nullptr));
        checkBox_none->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\205\250\351\203\250/\346\227\240", nullptr));
        checkBox_base->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\237\272\345\272\247\357\274\2100\357\274\211", nullptr));
        checkBox_toolCoord->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\267\245\345\205\267\345\235\220\346\240\207\347\263\273", nullptr));
        checkBox_referCoord->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\217\202\350\200\203\345\235\220\346\240\207\347\263\273", nullptr));
        checkBox_robotFlank->setText(QCoreApplication::translate("CFormDemonstratorClass", "\346\234\272\345\231\250\344\272\272\346\263\225\345\205\260", nullptr));
        checkBox_J1->setText(QCoreApplication::translate("CFormDemonstratorClass", "1", nullptr));
        checkBox_J2->setText(QCoreApplication::translate("CFormDemonstratorClass", "2", nullptr));
        checkBox_J3->setText(QCoreApplication::translate("CFormDemonstratorClass", "3", nullptr));
        checkBox_J6->setText(QCoreApplication::translate("CFormDemonstratorClass", "6", nullptr));
        checkBox_J5->setText(QCoreApplication::translate("CFormDemonstratorClass", "5", nullptr));
        checkBox_J4->setText(QCoreApplication::translate("CFormDemonstratorClass", "4", nullptr));
        label_15->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\205\263\350\212\202\350\275\264\346\211\213\345\212\250", nullptr));
        pushBt_backToZero->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\210\235\345\247\213\344\275\215\347\275\256", nullptr));
        label_16->setText(QCoreApplication::translate("CFormDemonstratorClass", "A1\357\274\232", nullptr));
        label_17->setText(QCoreApplication::translate("CFormDemonstratorClass", "A2\357\274\232", nullptr));
        label_18->setText(QCoreApplication::translate("CFormDemonstratorClass", "A3\357\274\232", nullptr));
        label_19->setText(QCoreApplication::translate("CFormDemonstratorClass", "A4\357\274\232", nullptr));
        label_20->setText(QCoreApplication::translate("CFormDemonstratorClass", "A5\357\274\232", nullptr));
        label_21->setText(QCoreApplication::translate("CFormDemonstratorClass", "A6\357\274\232", nullptr));
        label->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\220\215\347\247\260\357\274\232", nullptr));
        pushBt_parameters->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\217\202\346\225\260", nullptr));
        label_J1_min->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J2_min->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J3_min->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J4_min->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J5_min->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J6_min->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J6_max->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J4_max->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J1_max->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J2_max->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J3_max->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_J5_max->setText(QCoreApplication::translate("CFormDemonstratorClass", "TextLabel", nullptr));
        label_3->setText(QCoreApplication::translate("CFormDemonstratorClass", "\345\267\245\345\205\267\345\235\220\346\240\207\347\263\273", nullptr));
        label_4->setText(QCoreApplication::translate("CFormDemonstratorClass", "\347\233\270\345\257\271\344\272\216\346\234\272\345\231\250\344\272\272\346\263\225\345\205\260", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormDemonstratorClass: public Ui_CFormDemonstratorClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMDEMONSTRATOR_H
