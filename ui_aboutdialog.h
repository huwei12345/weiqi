/********************************************************************************
** Form generated from reading UI file 'aboutdialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_ABOUTDIALOG_H
#define UI_ABOUTDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_AboutDialog
{
public:
    QVBoxLayout *verticalLayout;
    QLabel *dialogTitle;
    QWidget *iconNameWidget;
    QHBoxLayout *iconNameLayout;
    QLabel *label_4;
    QLabel *label_5;
    QLabel *label_2;
    QLabel *label_3;
    QSpacerItem *verticalSpacer;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *AboutDialog)
    {
        if (AboutDialog->objectName().isEmpty())
            AboutDialog->setObjectName(QString::fromUtf8("AboutDialog"));
        AboutDialog->resize(360, 300);
        verticalLayout = new QVBoxLayout(AboutDialog);
        verticalLayout->setSpacing(8);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        dialogTitle = new QLabel(AboutDialog);
        dialogTitle->setObjectName(QString::fromUtf8("dialogTitle"));
        QFont font;
        font.setPointSize(14);
        font.setBold(true);
        dialogTitle->setFont(font);
        dialogTitle->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(dialogTitle);

        iconNameWidget = new QWidget(AboutDialog);
        iconNameWidget->setObjectName(QString::fromUtf8("iconNameWidget"));
        iconNameLayout = new QHBoxLayout(iconNameWidget);
        iconNameLayout->setSpacing(12);
        iconNameLayout->setObjectName(QString::fromUtf8("iconNameLayout"));
        label_4 = new QLabel(iconNameWidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setMaximumSize(QSize(64, 64));
        label_4->setPixmap(QPixmap(QString::fromUtf8(":/images/appIcon.jpg")));
        label_4->setScaledContents(true);

        iconNameLayout->addWidget(label_4);

        label_5 = new QLabel(iconNameWidget);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        QFont font1;
        font1.setPointSize(22);
        label_5->setFont(font1);

        iconNameLayout->addWidget(label_5);


        verticalLayout->addWidget(iconNameWidget);

        label_2 = new QLabel(AboutDialog);
        label_2->setObjectName(QString::fromUtf8("label_2"));
        label_2->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label_2);

        label_3 = new QLabel(AboutDialog);
        label_3->setObjectName(QString::fromUtf8("label_3"));
        label_3->setAlignment(Qt::AlignCenter);

        verticalLayout->addWidget(label_3);

        verticalSpacer = new QSpacerItem(20, 10, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        buttonBox = new QDialogButtonBox(AboutDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Ok);

        verticalLayout->addWidget(buttonBox);


        retranslateUi(AboutDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), AboutDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), AboutDialog, SLOT(reject()));

        QMetaObject::connectSlotsByName(AboutDialog);
    } // setupUi

    void retranslateUi(QDialog *AboutDialog)
    {
        AboutDialog->setWindowTitle(QCoreApplication::translate("AboutDialog", "\345\205\263\344\272\216", nullptr));
        dialogTitle->setText(QCoreApplication::translate("AboutDialog", "\345\205\263\344\272\216", nullptr));
        label_4->setText(QString());
        label_5->setText(QCoreApplication::translate("AboutDialog", "WeiQiHelper", nullptr));
        label_2->setText(QCoreApplication::translate("AboutDialog", "WeiQiHelper 1.0.0", nullptr));
        label_3->setText(QCoreApplication::translate("AboutDialog", "\347\211\210\346\235\203\346\211\200\346\234\211(C) Wei Hu", nullptr));
    } // retranslateUi

};

namespace Ui {
    class AboutDialog: public Ui_AboutDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_ABOUTDIALOG_H
