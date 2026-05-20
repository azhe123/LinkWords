/********************************************************************************
** Form generated from reading UI file 'ai_part.ui'
**
** Created by: Qt User Interface Compiler version 6.5.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_AI_PART_H
#define UI_AI_PART_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AI_part
{
public:
    QWidget *centralwidget;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *AI_part)
    {
        if (AI_part->objectName().isEmpty())
            AI_part->setObjectName("AI_part");
        AI_part->resize(800, 600);
        centralwidget = new QWidget(AI_part);
        centralwidget->setObjectName("centralwidget");
        AI_part->setCentralWidget(centralwidget);
        menubar = new QMenuBar(AI_part);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 18));
        AI_part->setMenuBar(menubar);
        statusbar = new QStatusBar(AI_part);
        statusbar->setObjectName("statusbar");
        AI_part->setStatusBar(statusbar);

        retranslateUi(AI_part);

        QMetaObject::connectSlotsByName(AI_part);
    } // setupUi

    void retranslateUi(QMainWindow *AI_part)
    {
        AI_part->setWindowTitle(QCoreApplication::translate("AI_part", "AI_part", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AI_part: public Ui_AI_part {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_AI_PART_H
