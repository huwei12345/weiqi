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
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QToolBox>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_DeepAnalyzeDialog
{
public:
    QVBoxLayout *mainLayout;
    QLabel *dialogTitle;
    QToolBox *toolBox;
    QWidget *blackPage;
    QVBoxLayout *blackPageLayout;
    QWidget *blackChartContainer;
    QHBoxLayout *blackChartLayout;
    QLabel *blackAgreementLabel;
    QWidget *whitePage;
    QVBoxLayout *whitePageLayout;
    QWidget *whiteChartContainer;
    QHBoxLayout *whiteChartLayout;
    QLabel *whiteAgreementLabel;
    QWidget *winRateContainer;
    QVBoxLayout *winRateLayout;
    QDialogButtonBox *buttonBox;

    void setupUi(QDialog *DeepAnalyzeDialog)
    {
        if (DeepAnalyzeDialog->objectName().isEmpty())
            DeepAnalyzeDialog->setObjectName(QString::fromUtf8("DeepAnalyzeDialog"));
        DeepAnalyzeDialog->resize(900, 700);
        DeepAnalyzeDialog->setMinimumSize(QSize(700, 500));
        mainLayout = new QVBoxLayout(DeepAnalyzeDialog);
        mainLayout->setSpacing(6);
        mainLayout->setObjectName(QString::fromUtf8("mainLayout"));
        mainLayout->setContentsMargins(8, 8, 8, 8);
        dialogTitle = new QLabel(DeepAnalyzeDialog);
        dialogTitle->setObjectName(QString::fromUtf8("dialogTitle"));
        QFont font;
        font.setPointSize(16);
        font.setBold(true);
        dialogTitle->setFont(font);
        dialogTitle->setAlignment(Qt::AlignCenter);

        mainLayout->addWidget(dialogTitle);

        toolBox = new QToolBox(DeepAnalyzeDialog);
        toolBox->setObjectName(QString::fromUtf8("toolBox"));
        blackPage = new QWidget();
        blackPage->setObjectName(QString::fromUtf8("blackPage"));
        blackPageLayout = new QVBoxLayout(blackPage);
        blackPageLayout->setSpacing(4);
        blackPageLayout->setObjectName(QString::fromUtf8("blackPageLayout"));
        blackChartContainer = new QWidget(blackPage);
        blackChartContainer->setObjectName(QString::fromUtf8("blackChartContainer"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(blackChartContainer->sizePolicy().hasHeightForWidth());
        blackChartContainer->setSizePolicy(sizePolicy);
        blackChartLayout = new QHBoxLayout(blackChartContainer);
        blackChartLayout->setSpacing(4);
        blackChartLayout->setObjectName(QString::fromUtf8("blackChartLayout"));

        blackPageLayout->addWidget(blackChartContainer);

        blackAgreementLabel = new QLabel(blackPage);
        blackAgreementLabel->setObjectName(QString::fromUtf8("blackAgreementLabel"));
        blackAgreementLabel->setAlignment(Qt::AlignCenter);

        blackPageLayout->addWidget(blackAgreementLabel);

        toolBox->addItem(blackPage, QString::fromUtf8("\351\273\221\346\226\271"));
        whitePage = new QWidget();
        whitePage->setObjectName(QString::fromUtf8("whitePage"));
        whitePageLayout = new QVBoxLayout(whitePage);
        whitePageLayout->setSpacing(4);
        whitePageLayout->setObjectName(QString::fromUtf8("whitePageLayout"));
        whiteChartContainer = new QWidget(whitePage);
        whiteChartContainer->setObjectName(QString::fromUtf8("whiteChartContainer"));
        sizePolicy.setHeightForWidth(whiteChartContainer->sizePolicy().hasHeightForWidth());
        whiteChartContainer->setSizePolicy(sizePolicy);
        whiteChartLayout = new QHBoxLayout(whiteChartContainer);
        whiteChartLayout->setSpacing(4);
        whiteChartLayout->setObjectName(QString::fromUtf8("whiteChartLayout"));

        whitePageLayout->addWidget(whiteChartContainer);

        whiteAgreementLabel = new QLabel(whitePage);
        whiteAgreementLabel->setObjectName(QString::fromUtf8("whiteAgreementLabel"));
        whiteAgreementLabel->setAlignment(Qt::AlignCenter);

        whitePageLayout->addWidget(whiteAgreementLabel);

        toolBox->addItem(whitePage, QString::fromUtf8("\347\231\275\346\226\271"));

        mainLayout->addWidget(toolBox);

        winRateContainer = new QWidget(DeepAnalyzeDialog);
        winRateContainer->setObjectName(QString::fromUtf8("winRateContainer"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(winRateContainer->sizePolicy().hasHeightForWidth());
        winRateContainer->setSizePolicy(sizePolicy1);
        winRateContainer->setMinimumSize(QSize(0, 180));
        winRateLayout = new QVBoxLayout(winRateContainer);
        winRateLayout->setSpacing(0);
        winRateLayout->setObjectName(QString::fromUtf8("winRateLayout"));
        winRateLayout->setContentsMargins(0, 0, 0, 0);

        mainLayout->addWidget(winRateContainer);

        buttonBox = new QDialogButtonBox(DeepAnalyzeDialog);
        buttonBox->setObjectName(QString::fromUtf8("buttonBox"));
        buttonBox->setOrientation(Qt::Horizontal);
        buttonBox->setStandardButtons(QDialogButtonBox::Ok);

        mainLayout->addWidget(buttonBox);


        retranslateUi(DeepAnalyzeDialog);
        QObject::connect(buttonBox, SIGNAL(accepted()), DeepAnalyzeDialog, SLOT(accept()));
        QObject::connect(buttonBox, SIGNAL(rejected()), DeepAnalyzeDialog, SLOT(reject()));

        toolBox->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(DeepAnalyzeDialog);
    } // setupUi

    void retranslateUi(QDialog *DeepAnalyzeDialog)
    {
        DeepAnalyzeDialog->setWindowTitle(QCoreApplication::translate("DeepAnalyzeDialog", "\351\271\260\347\234\274\345\210\206\346\236\220", nullptr));
        dialogTitle->setText(QCoreApplication::translate("DeepAnalyzeDialog", "\351\271\260\347\234\274\347\263\273\347\273\237", nullptr));
        blackAgreementLabel->setText(QString());
        toolBox->setItemText(toolBox->indexOf(blackPage), QCoreApplication::translate("DeepAnalyzeDialog", "\351\273\221\346\226\271", nullptr));
        whiteAgreementLabel->setText(QString());
        toolBox->setItemText(toolBox->indexOf(whitePage), QCoreApplication::translate("DeepAnalyzeDialog", "\347\231\275\346\226\271", nullptr));
    } // retranslateUi

};

namespace Ui {
    class DeepAnalyzeDialog: public Ui_DeepAnalyzeDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_DEEPANALYZEDIALOG_H
