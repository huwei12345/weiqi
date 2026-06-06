/********************************************************************************
** Form generated from reading UI file 'deepanalyzedialog.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_DEEPANALYZEDIALOG_H
#define UI_DEEPANALYZEDIALOG_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDialog>
#include <QtWidgets/QDialogButtonBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DeepAnalyzeDialog
{
public:
    QVBoxLayout *verticalLayout_2;
    QLabel *titleLabel;
    QToolBox *toolBox;
    QWidget *page;
    QVBoxLayout *verticalLayout;
    QLabel *blackStatsLabel;
    QWidget *blackChartContainer;
    QVBoxLayout *blackChartLayout;
    QWidget *page_2;
    QVBoxLayout *verticalLayout_3;
    QLabel *whiteStatsLabel;
    QWidget *whiteChartContainer;
    QVBoxLayout *whiteChartLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DeepAnalyzeDialog)
    {
        if (DeepAnalyzeDialog->objectName().isEmpty())
            DeepAnalyzeDialog->setObjectName(QString::fromUtf8("DeepAnalyzeDialog"));
        DeepAnalyzeDialog->resize(856, 643);
        verticalLayout_2 = new QVBoxLayout(DeepAnalyzeDialog);
        verticalLayout_2->setObjectName(QString::fromUtf8("verticalLayout_2"));
        titleLabel = new QLabel(DeepAnalyzeDialog);
        titleLabel->setObjectName(QString::fromUtf8("titleLabel"));
        QFont font;
        font.setPointSize(18);
        font.setBold(true);
        titleLabel->setFont(font);
        titleLabel->setAlignment(Qt::AlignCenter);

        verticalLayout_2->addWidget(titleLabel);

        toolBox = new QToolBox(DeepAnalyzeDialog);
        toolBox->setObjectName(QString::fromUtf8("toolBox"));
        page = new QWidget();
        page->setObjectName(QString::fromUtf8("page"));
        page->setGeometry(QRect(0, 0, 834, 469));
        verticalLayout = new QVBoxLayout(page);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        blackStatsLabel = new QLabel(page);
        blackStatsLabel->setObjectName(QString::fromUtf8("blackStatsLabel"));
        blackStatsLabel->setAlignment(Qt::AlignLeading|Qt::AlignTop);

        verticalLayout->addWidget(blackStatsLabel);

        blackChartContainer = new QWidget(page);
        blackChartContainer->setObjectName(QString::fromUtf8("blackChartContainer"));
        blackChartLayout = new QVBoxLayout(blackChartContainer);
        blackChartLayout->setSpacing(0);
        blackChartLayout->setObjectName(QString::fromUtf8("blackChartLayout"));
        blackChartLayout->setContentsMargins(0, 0, 0, 0);

        verticalLayout->addWidget(blackChartContainer);

        toolBox->addItem(page, QString::fromUtf8("\351\273\221\346\226\271"));
        page_2 = new QWidget();
        page_2->setObjectName(QString::fromUtf8("page_2"));
        page_2->setGeometry(QRect(0, 0, 834, 469));
        verticalLayout_3 = new QVBoxLayout(page_2);
        verticalLayout_3->setObjectName(QString::fromUtf8("verticalLayout_3"));
        whiteStatsLabel = new QLabel(page_2);
        whiteStatsLabel->setObjectName(QString::fromUtf8("whiteStatsLabel"));
        whiteStatsLabel->setAlignment(Qt::AlignLeading|Qt::AlignTop);

        verticalLayout_3->addWidget(whiteStatsLabel);

        whiteChartContainer = new QWidget(page_2);
        whiteChartContainer->setObjectName(QString::fromUtf8("whiteChartContainer"));
        whiteChartLayout = new QVBoxLayout(whiteChartContainer);
        whiteChartLayout->setSpacing(0);
        whiteChartLayout->setObjectName(QString::fromUtf8("whiteChartLayout"));
        whiteChartLayout->setContentsMargins(0, 0, 0, 0);

        verticalLayout_3->addWidget(whiteChartContainer);

        toolBox->addItem(page_2, QString::fromUtf8("\347\231\275\346\226\271"));

        verticalLayout_2->addWidget(toolBox);

        buttonBox = new QDialogButtonBox(DeepAnalyzeDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Ok);

        verticalLayout_2->addWidget(buttonBox);


        retranslateUi(DeepAnalyzeDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), DeepAnalyzeDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DeepAnalyzeDialog, SLOT(reject()));

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(DeepAnalyzeDialog);
    } // setupUi

    void retranslateUi(QDialog *DeepAnalyzeDialog)
    {
        DeepAnalyzeDialog->setWindowTitle(QCoreApplication::translate("DeepAnalyzeDialog", "\351\271\260\347\234\274\347\263\273\347\273\237", nullptr));
        titleLabel->setText(QCoreApplication::translate("DeepAnalyzeDialog", "\351\271\260\347\234\274\347\263\273\347\273\237", nullptr));
        blackStatsLabel->setText(QCoreApplication::translate("DeepAnalyzeDialog", "\347\273\237\350\256\241\344\277\241\346\201\257", nullptr));
        toolBox->setItemText(toolBox->indexOf(page), QCoreApplication::translate("DeepAnalyzeDialog", "\351\273\221\346\226\271", nullptr));
        whiteStatsLabel->setText(QCoreApplication::translate("DeepAnalyzeDialog", "\347\273\237\350\256\241\344\277\241\346\201\257", nullptr));
        toolBox->setItemText(toolBox->indexOf(page_2), QCoreApplication::translate("DeepAnalyzeDialog", "\347\231\275\346\226\271", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DeepAnalyzeDialog: public Ui_DeepAnalyzeDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEEPANALYZEDIALOG_H
