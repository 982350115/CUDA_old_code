/********************************************************************************
** Form generated from reading UI file 'CFormObstacleSet.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CFORMOBSTACLESET_H
#define UI_CFORMOBSTACLESET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CFormObstacleSetClass
{
public:
    QTableView *tableView_obstaclesSelect;
    QLabel *label;
    QPushButton *pushBt_Done;
    QLineEdit *lineEdit_Name;

    void setupUi(QWidget *CFormObstacleSetClass)
    {
        if (CFormObstacleSetClass->objectName().isEmpty())
            CFormObstacleSetClass->setObjectName(QString::fromUtf8("CFormObstacleSetClass"));
        CFormObstacleSetClass->resize(548, 315);
        tableView_obstaclesSelect = new QTableView(CFormObstacleSetClass);
        tableView_obstaclesSelect->setObjectName(QString::fromUtf8("tableView_obstaclesSelect"));
        tableView_obstaclesSelect->setGeometry(QRect(10, 50, 521, 221));
        label = new QLabel(CFormObstacleSetClass);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(180, 20, 131, 16));
        pushBt_Done = new QPushButton(CFormObstacleSetClass);
        pushBt_Done->setObjectName(QString::fromUtf8("pushBt_Done"));
        pushBt_Done->setGeometry(QRect(450, 280, 75, 24));
        lineEdit_Name = new QLineEdit(CFormObstacleSetClass);
        lineEdit_Name->setObjectName(QString::fromUtf8("lineEdit_Name"));
        lineEdit_Name->setGeometry(QRect(10, 20, 161, 21));
        lineEdit_Name->setReadOnly(true);

        retranslateUi(CFormObstacleSetClass);
        QObject::connect(pushBt_Done, SIGNAL(clicked()), CFormObstacleSetClass, SLOT(slotObstacleSelectedDone()));

        QMetaObject::connectSlotsByName(CFormObstacleSetClass);
    } // setupUi

    void retranslateUi(QWidget *CFormObstacleSetClass)
    {
        CFormObstacleSetClass->setWindowTitle(QCoreApplication::translate("CFormObstacleSetClass", "CFormObstacleSet", nullptr));
        label->setText(QCoreApplication::translate("CFormObstacleSetClass", "\351\200\211\346\213\251\344\275\234\344\270\272\351\232\234\347\242\215\347\232\204\351\203\250\344\273\266\357\274\232", nullptr));
        pushBt_Done->setText(QCoreApplication::translate("CFormObstacleSetClass", "\347\241\256\345\256\232", nullptr));
    } // retranslateUi

};

namespace Ui {
    class CFormObstacleSetClass: public Ui_CFormObstacleSetClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CFORMOBSTACLESET_H
