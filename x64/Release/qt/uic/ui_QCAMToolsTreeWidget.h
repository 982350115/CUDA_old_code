/********************************************************************************
** Form generated from reading UI file 'QCAMToolsTreeWidget.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QCAMTOOLSTREEWIDGET_H
#define UI_QCAMTOOLSTREEWIDGET_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QWidget>
#include "camtoolstreeview.h"

QT_BEGIN_NAMESPACE

class Ui_QCAMToolsTreeWidgetClass
{
public:
    QHBoxLayout *horizontalLayout;
    CAMToolsTreeView *treeView;

    void setupUi(QWidget *QCAMToolsTreeWidgetClass)
    {
        if (QCAMToolsTreeWidgetClass->objectName().isEmpty())
            QCAMToolsTreeWidgetClass->setObjectName(QString::fromUtf8("QCAMToolsTreeWidgetClass"));
        QCAMToolsTreeWidgetClass->resize(304, 737);
        horizontalLayout = new QHBoxLayout(QCAMToolsTreeWidgetClass);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setContentsMargins(11, 11, 11, 11);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 0, 0, 0);
        treeView = new CAMToolsTreeView(QCAMToolsTreeWidgetClass);
        treeView->setObjectName(QString::fromUtf8("treeView"));
        treeView->setStyleSheet(QString::fromUtf8("QTreeView::item {\n"
"        height: 50px;\n"
"        width:30px\n"
"    }"));

        horizontalLayout->addWidget(treeView);


        retranslateUi(QCAMToolsTreeWidgetClass);

        QMetaObject::connectSlotsByName(QCAMToolsTreeWidgetClass);
    } // setupUi

    void retranslateUi(QWidget *QCAMToolsTreeWidgetClass)
    {
        QCAMToolsTreeWidgetClass->setWindowTitle(QCoreApplication::translate("QCAMToolsTreeWidgetClass", "QCAMToolsTreeWidget", nullptr));
    } // retranslateUi

};

namespace Ui {
    class QCAMToolsTreeWidgetClass: public Ui_QCAMToolsTreeWidgetClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QCAMTOOLSTREEWIDGET_H
