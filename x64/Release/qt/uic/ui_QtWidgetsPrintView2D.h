/********************************************************************************
** Form generated from reading UI file 'QtWidgetsPrintView2D.ui'
**
** Created by: Qt User Interface Compiler version 6.2.5
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_QTWIDGETSPRINTVIEW2D_H
#define UI_QTWIDGETSPRINTVIEW2D_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_QtWidgetsPrintView2DClass
{
public:
    QWidget *centralWidget;
    QMenuBar *menuBar;
    QToolBar *mainToolBar;
    QStatusBar *statusBar;
    QDockWidget *dockWidget;
    QWidget *dockWidgetContents;

    void setupUi(QMainWindow *QtWidgetsPrintView2DClass)
    {
        if (QtWidgetsPrintView2DClass->objectName().isEmpty())
            QtWidgetsPrintView2DClass->setObjectName(QString::fromUtf8("QtWidgetsPrintView2DClass"));
        QtWidgetsPrintView2DClass->resize(963, 570);
        QSizePolicy sizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(QtWidgetsPrintView2DClass->sizePolicy().hasHeightForWidth());
        QtWidgetsPrintView2DClass->setSizePolicy(sizePolicy);
        centralWidget = new QWidget(QtWidgetsPrintView2DClass);
        centralWidget->setObjectName(QString::fromUtf8("centralWidget"));
        QtWidgetsPrintView2DClass->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(QtWidgetsPrintView2DClass);
        menuBar->setObjectName(QString::fromUtf8("menuBar"));
        menuBar->setGeometry(QRect(0, 0, 963, 22));
        QtWidgetsPrintView2DClass->setMenuBar(menuBar);
        mainToolBar = new QToolBar(QtWidgetsPrintView2DClass);
        mainToolBar->setObjectName(QString::fromUtf8("mainToolBar"));
        QtWidgetsPrintView2DClass->addToolBar(Qt::TopToolBarArea, mainToolBar);
        statusBar = new QStatusBar(QtWidgetsPrintView2DClass);
        statusBar->setObjectName(QString::fromUtf8("statusBar"));
        QtWidgetsPrintView2DClass->setStatusBar(statusBar);
        dockWidget = new QDockWidget(QtWidgetsPrintView2DClass);
        dockWidget->setObjectName(QString::fromUtf8("dockWidget"));
        dockWidgetContents = new QWidget();
        dockWidgetContents->setObjectName(QString::fromUtf8("dockWidgetContents"));
        dockWidget->setWidget(dockWidgetContents);
        QtWidgetsPrintView2DClass->addDockWidget(Qt::RightDockWidgetArea, dockWidget);

        retranslateUi(QtWidgetsPrintView2DClass);

        QMetaObject::connectSlotsByName(QtWidgetsPrintView2DClass);
    } // setupUi

    void retranslateUi(QMainWindow *QtWidgetsPrintView2DClass)
    {
        QtWidgetsPrintView2DClass->setWindowTitle(QCoreApplication::translate("QtWidgetsPrintView2DClass", "QtWidgetsPrintView2D", nullptr));
    } // retranslateUi

};

namespace Ui {
    class QtWidgetsPrintView2DClass: public Ui_QtWidgetsPrintView2DClass {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_QTWIDGETSPRINTVIEW2D_H
