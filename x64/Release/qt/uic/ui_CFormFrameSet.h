/********************************************************************************
** Form generated from reading UI file 'CFormFrameSet.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMFRAMESET_H
#define UI_CFORMFRAMESET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormFrameSetClass
{
public:
    QLabel *label;
    QLineEdit *lineEdit_Name;
    QCheckBox *checkBox_visiable;
    QLabel *label_2;
    QComboBox *comboBox_frames;
    QComboBox *comboBox_referCoordUnit;
    QLineEdit *lineEdit_R2T3;
    QLineEdit *lineEdit_R2T1;
    QLineEdit *lineEdit_R2T2;
    QLineEdit *lineEdit_R2T4;
    QLineEdit *lineEdit_R2T6;
    QLineEdit *lineEdit_R2T5;
    QPushButton *pushBt_ok;

    void setupUi(QWidget *CFormFrameSetClass)
    {
        if (CFormFrameSetClass->objectName().isEmpty())
            CFormFrameSetClass->setObjectName(QString::fromUtf8("CFormFrameSetClass"));
        CFormFrameSetClass->resize(402, 211);
        label = new QLabel(CFormFrameSetClass);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(20, 20, 53, 16));
        lineEdit_Name = new QLineEdit(CFormFrameSetClass);
        lineEdit_Name->setObjectName(QString::fromUtf8("lineEdit_Name"));
        lineEdit_Name->setGeometry(QRect(60, 20, 321, 21));
        checkBox_visiable = new QCheckBox(CFormFrameSetClass);
        checkBox_visiable->setObjectName(QString::fromUtf8("checkBox_visiable"));
        checkBox_visiable->setGeometry(QRect(20, 50, 80, 20));
        label_2 = new QLabel(CFormFrameSetClass);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setGeometry(QRect(20, 80, 121, 16));
        comboBox_frames = new QComboBox(CFormFrameSetClass);
        comboBox_frames->setObjectName(QString::fromUtf8("comboBox_frames"));
        comboBox_frames->setGeometry(QRect(150, 80, 231, 22));
        comboBox_referCoordUnit = new QComboBox(CFormFrameSetClass);
        comboBox_referCoordUnit->setObjectName(QString::fromUtf8("comboBox_referCoordUnit"));
        comboBox_referCoordUnit->setGeometry(QRect(20, 110, 361, 22));
        lineEdit_R2T3 = new QLineEdit(CFormFrameSetClass);
        lineEdit_R2T3->setObjectName(QString::fromUtf8("lineEdit_R2T3"));
        lineEdit_R2T3->setGeometry(QRect(140, 140, 61, 21));
        QPalette palette;
        QBrush brush(QColor(255, 255, 0, 255));
        brush.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Active, QPalette::Base, brush);
        QBrush brush1(QColor(255, 255, 255, 255));
        brush1.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        QBrush brush2(QColor(240, 240, 240, 255));
        brush2.setStyle(Qt::SolidPattern);
        palette.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2T3->setPalette(palette);
        lineEdit_R2T1 = new QLineEdit(CFormFrameSetClass);
        lineEdit_R2T1->setObjectName(QString::fromUtf8("lineEdit_R2T1"));
        lineEdit_R2T1->setGeometry(QRect(20, 140, 61, 21));
        QPalette palette1;
        QBrush brush3(QColor(255, 85, 127, 255));
        brush3.setStyle(Qt::SolidPattern);
        palette1.setBrush(QPalette::Active, QPalette::Base, brush3);
        palette1.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette1.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2T1->setPalette(palette1);
        lineEdit_R2T1->setAutoFillBackground(false);
        lineEdit_R2T2 = new QLineEdit(CFormFrameSetClass);
        lineEdit_R2T2->setObjectName(QString::fromUtf8("lineEdit_R2T2"));
        lineEdit_R2T2->setGeometry(QRect(80, 140, 61, 21));
        QPalette palette2;
        QBrush brush4(QColor(255, 170, 127, 255));
        brush4.setStyle(Qt::SolidPattern);
        palette2.setBrush(QPalette::Active, QPalette::Base, brush4);
        palette2.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette2.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2T2->setPalette(palette2);
        lineEdit_R2T4 = new QLineEdit(CFormFrameSetClass);
        lineEdit_R2T4->setObjectName(QString::fromUtf8("lineEdit_R2T4"));
        lineEdit_R2T4->setGeometry(QRect(200, 140, 61, 21));
        QPalette palette3;
        QBrush brush5(QColor(170, 255, 0, 255));
        brush5.setStyle(Qt::SolidPattern);
        palette3.setBrush(QPalette::Active, QPalette::Base, brush5);
        palette3.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette3.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2T4->setPalette(palette3);
        lineEdit_R2T6 = new QLineEdit(CFormFrameSetClass);
        lineEdit_R2T6->setObjectName(QString::fromUtf8("lineEdit_R2T6"));
        lineEdit_R2T6->setGeometry(QRect(320, 140, 61, 21));
        QPalette palette4;
        QBrush brush6(QColor(170, 170, 255, 255));
        brush6.setStyle(Qt::SolidPattern);
        palette4.setBrush(QPalette::Active, QPalette::Base, brush6);
        palette4.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette4.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2T6->setPalette(palette4);
        lineEdit_R2T5 = new QLineEdit(CFormFrameSetClass);
        lineEdit_R2T5->setObjectName(QString::fromUtf8("lineEdit_R2T5"));
        lineEdit_R2T5->setGeometry(QRect(260, 140, 61, 21));
        QPalette palette5;
        QBrush brush7(QColor(170, 255, 255, 255));
        brush7.setStyle(Qt::SolidPattern);
        palette5.setBrush(QPalette::Active, QPalette::Base, brush7);
        palette5.setBrush(QPalette::Inactive, QPalette::Base, brush1);
        palette5.setBrush(QPalette::Disabled, QPalette::Base, brush2);
        lineEdit_R2T5->setPalette(palette5);
        pushBt_ok = new QPushButton(CFormFrameSetClass);
        pushBt_ok->setObjectName(QString::fromUtf8("pushBt_ok"));
        pushBt_ok->setGeometry(QRect(160, 180, 75, 24));

        retranslateUi(CFormFrameSetClass);
        QObject::connect(comboBox_frames, SIGNAL(currentIndexChanged(int)), CFormFrameSetClass, SLOT(slot_comboxChange(int)));
        QObject::connect(pushBt_ok, SIGNAL(clicked()), CFormFrameSetClass, SLOT(slot_finishEdit()));

        QMetaObject::connectSlotsByName(CFormFrameSetClass);
    } // setupUi

    void retranslateUi(QWidget *CFormFrameSetClass)
    {
        CFormFrameSetClass->setWindowTitle(QCoreApplication::translate("CFormFrameSetClass", "CFormFrameSet", nullptr));
        label->setText(QCoreApplication::translate("CFormFrameSetClass", "\345\220\215\347\247\260\357\274\232", nullptr));
        checkBox_visiable->setText(QCoreApplication::translate("CFormFrameSetClass", "\345\217\257\350\247\201", nullptr));
        label_2->setText(QCoreApplication::translate("CFormFrameSetClass", "\345\217\202\350\200\203\347\263\273\347\232\204\344\275\215\347\275\256\347\233\270\345\257\271\344\272\216\357\274\232", nullptr));
        pushBt_ok->setText(QCoreApplication::translate("CFormFrameSetClass", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormFrameSetClass: public Ui_CFormFrameSetClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMFRAMESET_H
