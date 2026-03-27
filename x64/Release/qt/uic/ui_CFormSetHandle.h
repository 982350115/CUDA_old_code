/********************************************************************************
** Form generated from reading UI file 'CFormSetHandle.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMSETHANDLE_H
#define UI_CFORMSETHANDLE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormSetHandleClass
{
public:
    QPushButton *pushBt_Done;
    QWidget *layoutWidget;
    QGridLayout *gridLayout_2;
    QLineEdit *lineEdit_NodeName;
    QLabel *label;
    QGroupBox *groupBox;
    QGridLayout *gridLayout;
    QLabel *label_2;
    QLineEdit *lineEdit_HandleLength;
    QLabel *label_4;
    QLabel *label_3;
    QLineEdit *lineEdit_StretchLength;
    QLabel *label_5;
    QGraphicsView *graphicsView;
    QLineEdit *lineEdit_Address;
    QPushButton *pushBt_InputModel;

    void setupUi(QWidget *CFormSetHandleClass)
    {
        if (CFormSetHandleClass->objectName().isEmpty())
            CFormSetHandleClass->setObjectName(QString::fromUtf8("CFormSetHandleClass"));
        CFormSetHandleClass->resize(304, 455);
        pushBt_Done = new QPushButton(CFormSetHandleClass);
        pushBt_Done->setObjectName(QString::fromUtf8("pushBt_Done"));
        pushBt_Done->setGeometry(QRect(110, 400, 75, 31));
        layoutWidget = new QWidget(CFormSetHandleClass);
        layoutWidget->setObjectName(QString::fromUtf8("layoutWidget"));
        layoutWidget->setGeometry(QRect(11, 22, 281, 361));
        gridLayout_2 = new QGridLayout(layoutWidget);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName(QString::fromUtf8("gridLayout_2"));
        gridLayout_2->setContentsMargins(0, 0, 0, 0);
        lineEdit_NodeName = new QLineEdit(layoutWidget);
        lineEdit_NodeName->setObjectName(QString::fromUtf8("lineEdit_NodeName"));

        gridLayout_2->addWidget(lineEdit_NodeName, 3, 1, 1, 2);

        label = new QLabel(layoutWidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setAlignment(Qt::AlignCenter);

        gridLayout_2->addWidget(label, 3, 0, 1, 1);

        groupBox = new QGroupBox(layoutWidget);
        groupBox->setObjectName(QString::fromUtf8("groupBox"));
        gridLayout = new QGridLayout(groupBox);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        label_2 = new QLabel(groupBox);
        label_2->setObjectName(QString::fromUtf8("label_2"));

        gridLayout->addWidget(label_2, 0, 0, 1, 1);

        lineEdit_HandleLength = new QLineEdit(groupBox);
        lineEdit_HandleLength->setObjectName(QString::fromUtf8("lineEdit_HandleLength"));

        gridLayout->addWidget(lineEdit_HandleLength, 0, 1, 1, 1);

        label_4 = new QLabel(groupBox);
        label_4->setObjectName(QString::fromUtf8("label_4"));

        gridLayout->addWidget(label_4, 0, 2, 1, 1);

        label_3 = new QLabel(groupBox);
        label_3->setObjectName(QString::fromUtf8("label_3"));

        gridLayout->addWidget(label_3, 1, 0, 1, 1);

        lineEdit_StretchLength = new QLineEdit(groupBox);
        lineEdit_StretchLength->setObjectName(QString::fromUtf8("lineEdit_StretchLength"));

        gridLayout->addWidget(lineEdit_StretchLength, 1, 1, 1, 1);

        label_5 = new QLabel(groupBox);
        label_5->setObjectName(QString::fromUtf8("label_5"));

        gridLayout->addWidget(label_5, 1, 2, 1, 1);


        gridLayout_2->addWidget(groupBox, 6, 0, 1, 3);

        graphicsView = new QGraphicsView(layoutWidget);
        graphicsView->setObjectName(QString::fromUtf8("graphicsView"));

        gridLayout_2->addWidget(graphicsView, 5, 0, 1, 3);

        lineEdit_Address = new QLineEdit(layoutWidget);
        lineEdit_Address->setObjectName(QString::fromUtf8("lineEdit_Address"));

        gridLayout_2->addWidget(lineEdit_Address, 2, 1, 1, 1);

        pushBt_InputModel = new QPushButton(layoutWidget);
        pushBt_InputModel->setObjectName(QString::fromUtf8("pushBt_InputModel"));

        gridLayout_2->addWidget(pushBt_InputModel, 2, 0, 1, 1);


        retranslateUi(CFormSetHandleClass);
        QObject::connect(pushBt_InputModel, SIGNAL(clicked()), CFormSetHandleClass, SLOT(slotInputModel()));
        QObject::connect(pushBt_Done, SIGNAL(clicked()), CFormSetHandleClass, SLOT(slotSetDone()));

        QMetaObject::connectSlotsByName(CFormSetHandleClass);
    } // setupUi

    void retranslateUi(QWidget *CFormSetHandleClass)
    {
        CFormSetHandleClass->setWindowTitle(QCoreApplication::translate("CFormSetHandleClass", "CFormSetHandle", nullptr));
        pushBt_Done->setText(QCoreApplication::translate("CFormSetHandleClass", "\345\256\214\346\210\220", nullptr));
        label->setText(QCoreApplication::translate("CFormSetHandleClass", "\345\210\200\346\237\204\345\220\215\347\247\260\357\274\232", nullptr));
        groupBox->setTitle(QCoreApplication::translate("CFormSetHandleClass", "\345\210\200\346\237\204\347\211\271\346\200\247", nullptr));
        label_2->setText(QCoreApplication::translate("CFormSetHandleClass", "\345\210\200\346\237\204\351\225\277\345\272\246\357\274\232", nullptr));
        label_4->setText(QCoreApplication::translate("CFormSetHandleClass", "mm", nullptr));
        label_3->setText(QCoreApplication::translate("CFormSetHandleClass", "\346\216\242\345\207\272\351\225\277\345\272\246\357\274\232", nullptr));
        label_5->setText(QCoreApplication::translate("CFormSetHandleClass", "mm", nullptr));
        pushBt_InputModel->setText(QCoreApplication::translate("CFormSetHandleClass", "\345\257\274\345\205\245\346\250\241\345\236\213\357\274\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormSetHandleClass: public Ui_CFormSetHandleClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMSETHANDLE_H
