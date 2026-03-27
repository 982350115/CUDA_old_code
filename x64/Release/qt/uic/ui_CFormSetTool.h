/********************************************************************************
** Form generated from reading UI file 'CFormSetTool.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSETTOOL_H
#define UI_CFORMSETTOOL_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QRadioButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormSetToolClass
{
public:
    QWidget *layoutWidget;
    QVBoxLayout *verticalLayout;
    QHBoxLayout *horizontalLayout;
    QLabel *label;
    QLineEdit *lineEdit_ToolName;
    QGroupBox *groupBox;
    QHBoxLayout *horizontalLayout_2;
    QRadioButton *radioBt_FlatEnd;
    QRadioButton *radioBt_BallEnd;
    QHBoxLayout *horizontalLayout_4;
    QLabel *label_3;
    QLineEdit *lineEdit_ToolRadius;
    QLabel *label_5;
    QHBoxLayout *horizontalLayout_3;
    QLabel *label_2;
    QLineEdit *lineEdit_ToolLength;
    QLabel *label_4;
    QHBoxLayout *horizontalLayout_5;
    QLabel *label_6;
    QLineEdit *lineEdit_ToolLength_Stretch;
    QLabel *label_7;
    QPushButton *pushBt_Done;

    void setupUi(QWidget *CFormSetToolClass)
    {
        if (CFormSetToolClass->objectName().isEmpty())
            CFormSetToolClass->setObjectName(QString::fromUtf8("CFormSetToolClass"));
        CFormSetToolClass->resize(368, 328);
        layoutWidget = new QWidget(CFormSetToolClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(20, 20, 331, 251));
        verticalLayout = new QVBoxLayout(layoutWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 0, 0, 0);
        horizontalLayout = new QHBoxLayout();
        horizontalLayout->setSpacing(6);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        label = new QLabel(layoutWidget);
        label->setObjectName(QString::fromUtf8("label"));

        horizontalLayout->addWidget(label);

        lineEdit_ToolName = new QLineEdit(layoutWidget);
        lineEdit_ToolName->setObjectName(QString::fromUtf8("lineEdit_ToolName"));

        horizontalLayout->addWidget(lineEdit_ToolName);


        verticalLayout->addLayout(horizontalLayout);

        groupBox = new QGroupBox(layoutWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        horizontalLayout_2 = new QHBoxLayout(groupBox);
        horizontalLayout_2->setSpacing(6);
        horizontalLayout_2->setContentsMargins(11, 11, 11, 11);
        horizontalLayout_2->setObjectName(QString::fromUtf8("horizontalLayout_2"));
        radioBt_FlatEnd = new QRadioButton(groupBox);
        radioBt_FlatEnd->setObjectName(QString::fromUtf8("radioBt_FlatEnd"));

        horizontalLayout_2->addWidget(radioBt_FlatEnd, 0, Qt::AlignHCenter);

        radioBt_BallEnd = new QRadioButton(groupBox);
        radioBt_BallEnd->setObjectName(QString::fromUtf8("radioBt_BallEnd"));

        horizontalLayout_2->addWidget(radioBt_BallEnd, 0, Qt::AlignHCenter);


        verticalLayout->addWidget(groupBox);

        horizontalLayout_4 = new QHBoxLayout();
        horizontalLayout_4->setSpacing(6);
        horizontalLayout_4->setObjectName(QString::fromUtf8("horizontalLayout_4"));
        label_3 = new QLabel(layoutWidget);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        horizontalLayout_4->addWidget(label_3);

        lineEdit_ToolRadius = new QLineEdit(layoutWidget);
        lineEdit_ToolRadius->setObjectName(QString::fromUtf8("lineEdit_ToolRadius"));

        horizontalLayout_4->addWidget(lineEdit_ToolRadius);

        label_5 = new QLabel(layoutWidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        horizontalLayout_4->addWidget(label_5);


        verticalLayout->addLayout(horizontalLayout_4);

        horizontalLayout_3 = new QHBoxLayout();
        horizontalLayout_3->setSpacing(6);
        horizontalLayout_3->setObjectName(QString::fromUtf8("horizontalLayout_3"));
        label_2 = new QLabel(layoutWidget);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        horizontalLayout_3->addWidget(label_2);

        lineEdit_ToolLength = new QLineEdit(layoutWidget);
        lineEdit_ToolLength->setObjectName(QString::fromUtf8("lineEdit_ToolLength"));

        horizontalLayout_3->addWidget(lineEdit_ToolLength);

        label_4 = new QLabel(layoutWidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        horizontalLayout_3->addWidget(label_4);


        verticalLayout->addLayout(horizontalLayout_3);

        horizontalLayout_5 = new QHBoxLayout();
        horizontalLayout_5->setSpacing(6);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        label_6 = new QLabel(layoutWidget);
        label_6->setObjectName(QString::fromUtf8("label_6"));

        horizontalLayout_5->addWidget(label_6);

        lineEdit_ToolLength_Stretch = new QLineEdit(layoutWidget);
        lineEdit_ToolLength_Stretch->setObjectName(QString::fromUtf8("lineEdit_ToolLength_Stretch"));

        horizontalLayout_5->addWidget(lineEdit_ToolLength_Stretch);

        label_7 = new QLabel(layoutWidget);
        label_7->setObjectName(QString::fromUtf8("label_7"));

        horizontalLayout_5->addWidget(label_7);


        verticalLayout->addLayout(horizontalLayout_5);

        pushBt_Done = new QPushButton(CFormSetToolClass);
        pushBt_Done->setObjectName(QString::fromUtf8("pushBt_Done"));
        pushBt_Done->setGeometry(QRect(140, 290, 81, 31));

        retranslateUi(CFormSetToolClass);
        QObject::connect(radioBt_FlatEnd, SIGNAL(clicked()), CFormSetToolClass, SLOT(slotOnBtToolFlat()));
        QObject::connect(radioBt_BallEnd, SIGNAL(clicked()), CFormSetToolClass, SLOT(slotOnBtToolBall()));
        QObject::connect(pushBt_Done, SIGNAL(clicked()), CFormSetToolClass, SLOT(slotDone()));

        QMetaObject::connectSlotsByName(CFormSetToolClass);
    } // setupUi

    void retranslateUi(QWidget *CFormSetToolClass)
    {
        CFormSetToolClass->setWindowTitle(QCoreApplication::translate("CFormSetToolClass", "CFormSetTool", nullptr));
        label->setText(QCoreApplication::translate("CFormSetToolClass", "\345\210\200\345\205\267\345\220\215\347\247\260\357\274\232", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormSetToolClass", "\345\210\200\345\205\267\347\261\273\345\236\213", nullptr));
        radioBt_FlatEnd->setText(QCoreApplication::translate("CFormSetToolClass", "\345\271\263\345\272\225\345\210\200", nullptr));
        radioBt_BallEnd->setText(QCoreApplication::translate("CFormSetToolClass", "\347\220\203\345\244\264\345\210\200", nullptr));
        label_3->setText(QCoreApplication::translate("CFormSetToolClass", "\345\210\200\345\205\267\345\215\212\345\276\204\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("CFormSetToolClass", "mm", nullptr));
        label_2->setText(QCoreApplication::translate("CFormSetToolClass", "\345\210\200\345\205\267\351\225\277\345\272\246\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("CFormSetToolClass", "mm", nullptr));
        label_6->setText(QCoreApplication::translate("CFormSetToolClass", "\345\256\211\350\243\205\344\274\270\345\207\272\357\274\232", nullptr));
        label_7->setText(QCoreApplication::translate("CFormSetToolClass", "mm", nullptr));
        pushBt_Done->setText(QCoreApplication::translate("CFormSetToolClass", "\345\256\214\346\210\220", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormSetToolClass: public Ui_CFormSetToolClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSETTOOL_H
