/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 5.14.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFormLayout>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPlainTextEdit>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSlider>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QSplitter>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <winratebar.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionguanyu;
    QAction *action;
    QAction *actionduqu;
    QAction *actioncunchu;
    QAction *actiontuichu;
    QAction *actionyonghu;
    QAction *actionundo;
    QAction *actionredo;
    QAction *actionjump;
    QAction *actiondelete;
    QAction *actiontry;
    QAction *actionsearchStep;
    QAction *actionjudgeWin;
    QAction *actionjudgeSituation;
    QAction *actionAIAnalysis;
    QAction *actionnextStep;
    QAction *setting;
    QAction *actionAIjudge;
    QAction *actionxuandian;
    QAction *actionfindDS;
    QAction *deepsearch;
    QWidget *centralwidget;
    QGridLayout *gridLayout;
    QLabel *statusLabel;
    QWidget *researchMatchToolbar;
    QHBoxLayout *researchMatchLayout;
    QLabel *researchLabel;
    QToolButton *storeBtn;
    QToolButton *LoadBtn;
    QToolButton *WinBtn;
    QToolButton *toolButton_2;
    QToolButton *toolButton_27;
    QToolButton *toolButton_4;
    QToolButton *clearBtn;
    QToolButton *toolButton;
    QToolButton *judgeBtn;
    QToolButton *AIJudge;
    QToolButton *toolButton_11;
    QToolButton *AIBtn;
    QToolButton *AIPlayBtn;
    QToolButton *addDSBtn;
    QFrame *separatorLine1;
    QLabel *matchLabel;
    QToolButton *RetractPiece;
    QToolButton *toolButton_8;
    QToolButton *toolButton_19;
    QToolButton *toolButton_9;
    QToolButton *giveUpBtn;
    QSpacerItem *researchMatchSpacer;
    QWidget *statePlaybackToolbar;
    QHBoxLayout *statePlaybackLayout;
    QLabel *pieceLabel;
    QToolButton *toolButton_20;
    QToolButton *toolButton_21;
    QToolButton *toolButton_22;
    QLabel *stateLabel;
    QToolButton *BAlwaysBtn;
    QToolButton *WAlwaysBtn;
    QToolButton *toolButton_25;
    QFrame *separatorLine2;
    QLabel *sliderLabel;
    QSlider *horizontalSlider;
    QToolButton *Begin;
    QToolButton *leftFive;
    QToolButton *leftOne;
    QPushButton *autoPlay;
    QToolButton *rightOne;
    QToolButton *rightFive;
    QToolButton *End;
    QLineEdit *pieceEdit;
    QPushButton *pushButton;
    QSpacerItem *statePlaybackSpacer;
    QSplitter *mainSplitter;
    QWidget *analyzePanel;
    QVBoxLayout *verticalLayout;
    WinRateBar *rateBar;
    QFrame *sepLine1;
    QWidget *statsPanel;
    QFormLayout *statsFormLayout;
    QLabel *winRateLabel;
    QLabel *winLabel;
    QLabel *terrLabel_name;
    QLabel *terrLabel;
    QLabel *calcLabel_name;
    QLabel *calcLabel;
    QSpacerItem *verticalSpacer;
    QWidget *panWidget;
    QHBoxLayout *horizontalLayout_5;
    QWidget *rightPanel;
    QVBoxLayout *rightPanelLayout;
    QTreeWidget *pieceTree;
    QPlainTextEdit *plainTextEdit;
    QMenuBar *menubar;
    QMenu *menu;
    QMenu *menu_2;
    QMenu *menu_3;
    QMenu *menu_4;
    QMenu *menu_5;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(1200, 750);
        actionguanyu = new QAction(MainWindow);
        actionguanyu->setObjectName(QString::fromUtf8("actionguanyu"));
        action = new QAction(MainWindow);
        action->setObjectName(QString::fromUtf8("action"));
        actionduqu = new QAction(MainWindow);
        actionduqu->setObjectName(QString::fromUtf8("actionduqu"));
        actioncunchu = new QAction(MainWindow);
        actioncunchu->setObjectName(QString::fromUtf8("actioncunchu"));
        actiontuichu = new QAction(MainWindow);
        actiontuichu->setObjectName(QString::fromUtf8("actiontuichu"));
        actionyonghu = new QAction(MainWindow);
        actionyonghu->setObjectName(QString::fromUtf8("actionyonghu"));
        actionundo = new QAction(MainWindow);
        actionundo->setObjectName(QString::fromUtf8("actionundo"));
        actionredo = new QAction(MainWindow);
        actionredo->setObjectName(QString::fromUtf8("actionredo"));
        actionjump = new QAction(MainWindow);
        actionjump->setObjectName(QString::fromUtf8("actionjump"));
        actiondelete = new QAction(MainWindow);
        actiondelete->setObjectName(QString::fromUtf8("actiondelete"));
        actiontry = new QAction(MainWindow);
        actiontry->setObjectName(QString::fromUtf8("actiontry"));
        actiontry->setCheckable(true);
        actionsearchStep = new QAction(MainWindow);
        actionsearchStep->setObjectName(QString::fromUtf8("actionsearchStep"));
        actionjudgeWin = new QAction(MainWindow);
        actionjudgeWin->setObjectName(QString::fromUtf8("actionjudgeWin"));
        actionjudgeSituation = new QAction(MainWindow);
        actionjudgeSituation->setObjectName(QString::fromUtf8("actionjudgeSituation"));
        actionAIAnalysis = new QAction(MainWindow);
        actionAIAnalysis->setObjectName(QString::fromUtf8("actionAIAnalysis"));
        actionnextStep = new QAction(MainWindow);
        actionnextStep->setObjectName(QString::fromUtf8("actionnextStep"));
        setting = new QAction(MainWindow);
        setting->setObjectName(QString::fromUtf8("setting"));
        actionAIjudge = new QAction(MainWindow);
        actionAIjudge->setObjectName(QString::fromUtf8("actionAIjudge"));
        actionxuandian = new QAction(MainWindow);
        actionxuandian->setObjectName(QString::fromUtf8("actionxuandian"));
        actionxuandian->setCheckable(true);
        actionfindDS = new QAction(MainWindow);
        actionfindDS->setObjectName(QString::fromUtf8("actionfindDS"));
        deepsearch = new QAction(MainWindow);
        deepsearch->setObjectName(QString::fromUtf8("deepsearch"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        gridLayout = new QGridLayout(centralwidget);
        gridLayout->setObjectName(QString::fromUtf8("gridLayout"));
        statusLabel = new QLabel(centralwidget);
        statusLabel->setObjectName(QString::fromUtf8("statusLabel"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(statusLabel->sizePolicy().hasHeightForWidth());
        statusLabel->setSizePolicy(sizePolicy);
        statusLabel->setMaximumSize(QSize(16777215, 28));
        statusLabel->setAlignment(Qt::AlignVCenter);
        statusLabel->setMargin(4);

        gridLayout->addWidget(statusLabel, 0, 0, 1, 1);

        researchMatchToolbar = new QWidget(centralwidget);
        researchMatchToolbar->setObjectName(QString::fromUtf8("researchMatchToolbar"));
        researchMatchLayout = new QHBoxLayout(researchMatchToolbar);
        researchMatchLayout->setObjectName(QString::fromUtf8("researchMatchLayout"));
        researchMatchLayout->setContentsMargins(-1, 2, -1, 2);
        researchLabel = new QLabel(researchMatchToolbar);
        researchLabel->setObjectName(QString::fromUtf8("researchLabel"));

        researchMatchLayout->addWidget(researchLabel);

        storeBtn = new QToolButton(researchMatchToolbar);
        storeBtn->setObjectName(QString::fromUtf8("storeBtn"));

        researchMatchLayout->addWidget(storeBtn);

        LoadBtn = new QToolButton(researchMatchToolbar);
        LoadBtn->setObjectName(QString::fromUtf8("LoadBtn"));

        researchMatchLayout->addWidget(LoadBtn);

        WinBtn = new QToolButton(researchMatchToolbar);
        WinBtn->setObjectName(QString::fromUtf8("WinBtn"));
        WinBtn->setCheckable(true);

        researchMatchLayout->addWidget(WinBtn);

        toolButton_2 = new QToolButton(researchMatchToolbar);
        toolButton_2->setObjectName(QString::fromUtf8("toolButton_2"));

        researchMatchLayout->addWidget(toolButton_2);

        toolButton_27 = new QToolButton(researchMatchToolbar);
        toolButton_27->setObjectName(QString::fromUtf8("toolButton_27"));

        researchMatchLayout->addWidget(toolButton_27);

        toolButton_4 = new QToolButton(researchMatchToolbar);
        toolButton_4->setObjectName(QString::fromUtf8("toolButton_4"));

        researchMatchLayout->addWidget(toolButton_4);

        clearBtn = new QToolButton(researchMatchToolbar);
        clearBtn->setObjectName(QString::fromUtf8("clearBtn"));

        researchMatchLayout->addWidget(clearBtn);

        toolButton = new QToolButton(researchMatchToolbar);
        toolButton->setObjectName(QString::fromUtf8("toolButton"));

        researchMatchLayout->addWidget(toolButton);

        judgeBtn = new QToolButton(researchMatchToolbar);
        judgeBtn->setObjectName(QString::fromUtf8("judgeBtn"));
        judgeBtn->setCheckable(true);
        judgeBtn->setChecked(false);

        researchMatchLayout->addWidget(judgeBtn);

        AIJudge = new QToolButton(researchMatchToolbar);
        AIJudge->setObjectName(QString::fromUtf8("AIJudge"));

        researchMatchLayout->addWidget(AIJudge);

        toolButton_11 = new QToolButton(researchMatchToolbar);
        toolButton_11->setObjectName(QString::fromUtf8("toolButton_11"));
        toolButton_11->setCheckable(true);

        researchMatchLayout->addWidget(toolButton_11);

        AIBtn = new QToolButton(researchMatchToolbar);
        AIBtn->setObjectName(QString::fromUtf8("AIBtn"));

        researchMatchLayout->addWidget(AIBtn);

        AIPlayBtn = new QToolButton(researchMatchToolbar);
        AIPlayBtn->setObjectName(QString::fromUtf8("AIPlayBtn"));
        AIPlayBtn->setCheckable(true);

        researchMatchLayout->addWidget(AIPlayBtn);

        addDSBtn = new QToolButton(researchMatchToolbar);
        addDSBtn->setObjectName(QString::fromUtf8("addDSBtn"));

        researchMatchLayout->addWidget(addDSBtn);

        separatorLine1 = new QFrame(researchMatchToolbar);
        separatorLine1->setObjectName(QString::fromUtf8("separatorLine1"));
        separatorLine1->setFrameShape(QFrame::VLine);
        separatorLine1->setFrameShadow(QFrame::Sunken);

        researchMatchLayout->addWidget(separatorLine1);

        matchLabel = new QLabel(researchMatchToolbar);
        matchLabel->setObjectName(QString::fromUtf8("matchLabel"));

        researchMatchLayout->addWidget(matchLabel);

        RetractPiece = new QToolButton(researchMatchToolbar);
        RetractPiece->setObjectName(QString::fromUtf8("RetractPiece"));

        researchMatchLayout->addWidget(RetractPiece);

        toolButton_8 = new QToolButton(researchMatchToolbar);
        toolButton_8->setObjectName(QString::fromUtf8("toolButton_8"));

        researchMatchLayout->addWidget(toolButton_8);

        toolButton_19 = new QToolButton(researchMatchToolbar);
        toolButton_19->setObjectName(QString::fromUtf8("toolButton_19"));

        researchMatchLayout->addWidget(toolButton_19);

        toolButton_9 = new QToolButton(researchMatchToolbar);
        toolButton_9->setObjectName(QString::fromUtf8("toolButton_9"));

        researchMatchLayout->addWidget(toolButton_9);

        giveUpBtn = new QToolButton(researchMatchToolbar);
        giveUpBtn->setObjectName(QString::fromUtf8("giveUpBtn"));

        researchMatchLayout->addWidget(giveUpBtn);

        researchMatchSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        researchMatchLayout->addItem(researchMatchSpacer);


        gridLayout->addWidget(researchMatchToolbar, 2, 0, 1, 1);

        statePlaybackToolbar = new QWidget(centralwidget);
        statePlaybackToolbar->setObjectName(QString::fromUtf8("statePlaybackToolbar"));
        statePlaybackLayout = new QHBoxLayout(statePlaybackToolbar);
        statePlaybackLayout->setObjectName(QString::fromUtf8("statePlaybackLayout"));
        statePlaybackLayout->setContentsMargins(-1, 2, -1, 2);
        pieceLabel = new QLabel(statePlaybackToolbar);
        pieceLabel->setObjectName(QString::fromUtf8("pieceLabel"));

        statePlaybackLayout->addWidget(pieceLabel);

        toolButton_20 = new QToolButton(statePlaybackToolbar);
        toolButton_20->setObjectName(QString::fromUtf8("toolButton_20"));

        statePlaybackLayout->addWidget(toolButton_20);

        toolButton_21 = new QToolButton(statePlaybackToolbar);
        toolButton_21->setObjectName(QString::fromUtf8("toolButton_21"));

        statePlaybackLayout->addWidget(toolButton_21);

        toolButton_22 = new QToolButton(statePlaybackToolbar);
        toolButton_22->setObjectName(QString::fromUtf8("toolButton_22"));

        statePlaybackLayout->addWidget(toolButton_22);

        stateLabel = new QLabel(statePlaybackToolbar);
        stateLabel->setObjectName(QString::fromUtf8("stateLabel"));

        statePlaybackLayout->addWidget(stateLabel);

        BAlwaysBtn = new QToolButton(statePlaybackToolbar);
        BAlwaysBtn->setObjectName(QString::fromUtf8("BAlwaysBtn"));

        statePlaybackLayout->addWidget(BAlwaysBtn);

        WAlwaysBtn = new QToolButton(statePlaybackToolbar);
        WAlwaysBtn->setObjectName(QString::fromUtf8("WAlwaysBtn"));

        statePlaybackLayout->addWidget(WAlwaysBtn);

        toolButton_25 = new QToolButton(statePlaybackToolbar);
        toolButton_25->setObjectName(QString::fromUtf8("toolButton_25"));

        statePlaybackLayout->addWidget(toolButton_25);

        separatorLine2 = new QFrame(statePlaybackToolbar);
        separatorLine2->setObjectName(QString::fromUtf8("separatorLine2"));
        separatorLine2->setFrameShape(QFrame::VLine);
        separatorLine2->setFrameShadow(QFrame::Sunken);

        statePlaybackLayout->addWidget(separatorLine2);

        sliderLabel = new QLabel(statePlaybackToolbar);
        sliderLabel->setObjectName(QString::fromUtf8("sliderLabel"));

        statePlaybackLayout->addWidget(sliderLabel);

        horizontalSlider = new QSlider(statePlaybackToolbar);
        horizontalSlider->setObjectName(QString::fromUtf8("horizontalSlider"));
        horizontalSlider->setOrientation(Qt::Horizontal);

        statePlaybackLayout->addWidget(horizontalSlider);

        Begin = new QToolButton(statePlaybackToolbar);
        Begin->setObjectName(QString::fromUtf8("Begin"));

        statePlaybackLayout->addWidget(Begin);

        leftFive = new QToolButton(statePlaybackToolbar);
        leftFive->setObjectName(QString::fromUtf8("leftFive"));

        statePlaybackLayout->addWidget(leftFive);

        leftOne = new QToolButton(statePlaybackToolbar);
        leftOne->setObjectName(QString::fromUtf8("leftOne"));

        statePlaybackLayout->addWidget(leftOne);

        autoPlay = new QPushButton(statePlaybackToolbar);
        autoPlay->setObjectName(QString::fromUtf8("autoPlay"));
        autoPlay->setMaximumSize(QSize(30, 25));
        autoPlay->setCheckable(true);

        statePlaybackLayout->addWidget(autoPlay);

        rightOne = new QToolButton(statePlaybackToolbar);
        rightOne->setObjectName(QString::fromUtf8("rightOne"));

        statePlaybackLayout->addWidget(rightOne);

        rightFive = new QToolButton(statePlaybackToolbar);
        rightFive->setObjectName(QString::fromUtf8("rightFive"));

        statePlaybackLayout->addWidget(rightFive);

        End = new QToolButton(statePlaybackToolbar);
        End->setObjectName(QString::fromUtf8("End"));

        statePlaybackLayout->addWidget(End);

        pieceEdit = new QLineEdit(statePlaybackToolbar);
        pieceEdit->setObjectName(QString::fromUtf8("pieceEdit"));

        statePlaybackLayout->addWidget(pieceEdit);

        pushButton = new QPushButton(statePlaybackToolbar);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));

        statePlaybackLayout->addWidget(pushButton);

        statePlaybackSpacer = new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum);

        statePlaybackLayout->addItem(statePlaybackSpacer);


        gridLayout->addWidget(statePlaybackToolbar, 3, 0, 1, 1);

        mainSplitter = new QSplitter(centralwidget);
        mainSplitter->setObjectName(QString::fromUtf8("mainSplitter"));
        mainSplitter->setOrientation(Qt::Horizontal);
        mainSplitter->setChildrenCollapsible(false);
        analyzePanel = new QWidget(mainSplitter);
        analyzePanel->setObjectName(QString::fromUtf8("analyzePanel"));
        verticalLayout = new QVBoxLayout(analyzePanel);
        verticalLayout->setSpacing(4);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(4, 4, 4, 4);
        rateBar = new WinRateBar(analyzePanel);
        rateBar->setObjectName(QString::fromUtf8("rateBar"));

        verticalLayout->addWidget(rateBar);

        sepLine1 = new QFrame(analyzePanel);
        sepLine1->setObjectName(QString::fromUtf8("sepLine1"));
        sepLine1->setFrameShape(QFrame::HLine);
        sepLine1->setFrameShadow(QFrame::Sunken);

        verticalLayout->addWidget(sepLine1);

        statsPanel = new QWidget(analyzePanel);
        statsPanel->setObjectName(QString::fromUtf8("statsPanel"));
        statsFormLayout = new QFormLayout(statsPanel);
        statsFormLayout->setObjectName(QString::fromUtf8("statsFormLayout"));
        statsFormLayout->setVerticalSpacing(6);
        statsFormLayout->setHorizontalSpacing(8);
        winRateLabel = new QLabel(statsPanel);
        winRateLabel->setObjectName(QString::fromUtf8("winRateLabel"));

        statsFormLayout->setWidget(0, QFormLayout::LabelRole, winRateLabel);

        winLabel = new QLabel(statsPanel);
        winLabel->setObjectName(QString::fromUtf8("winLabel"));
        winLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        statsFormLayout->setWidget(0, QFormLayout::FieldRole, winLabel);

        terrLabel_name = new QLabel(statsPanel);
        terrLabel_name->setObjectName(QString::fromUtf8("terrLabel_name"));

        statsFormLayout->setWidget(1, QFormLayout::LabelRole, terrLabel_name);

        terrLabel = new QLabel(statsPanel);
        terrLabel->setObjectName(QString::fromUtf8("terrLabel"));
        terrLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        statsFormLayout->setWidget(1, QFormLayout::FieldRole, terrLabel);

        calcLabel_name = new QLabel(statsPanel);
        calcLabel_name->setObjectName(QString::fromUtf8("calcLabel_name"));

        statsFormLayout->setWidget(2, QFormLayout::LabelRole, calcLabel_name);

        calcLabel = new QLabel(statsPanel);
        calcLabel->setObjectName(QString::fromUtf8("calcLabel"));
        calcLabel->setAlignment(Qt::AlignRight|Qt::AlignVCenter);

        statsFormLayout->setWidget(2, QFormLayout::FieldRole, calcLabel);


        verticalLayout->addWidget(statsPanel);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);

        mainSplitter->addWidget(analyzePanel);
        panWidget = new QWidget(mainSplitter);
        panWidget->setObjectName(QString::fromUtf8("panWidget"));
        horizontalLayout_5 = new QHBoxLayout(panWidget);
        horizontalLayout_5->setSpacing(0);
        horizontalLayout_5->setObjectName(QString::fromUtf8("horizontalLayout_5"));
        horizontalLayout_5->setContentsMargins(0, 0, 0, 0);
        mainSplitter->addWidget(panWidget);
        rightPanel = new QWidget(mainSplitter);
        rightPanel->setObjectName(QString::fromUtf8("rightPanel"));
        rightPanelLayout = new QVBoxLayout(rightPanel);
        rightPanelLayout->setSpacing(4);
        rightPanelLayout->setObjectName(QString::fromUtf8("rightPanelLayout"));
        rightPanelLayout->setContentsMargins(0, 0, 0, 0);
        pieceTree = new QTreeWidget(rightPanel);
        pieceTree->setObjectName(QString::fromUtf8("pieceTree"));

        rightPanelLayout->addWidget(pieceTree);

        plainTextEdit = new QPlainTextEdit(rightPanel);
        plainTextEdit->setObjectName(QString::fromUtf8("plainTextEdit"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(0);
        sizePolicy1.setHeightForWidth(plainTextEdit->sizePolicy().hasHeightForWidth());
        plainTextEdit->setSizePolicy(sizePolicy1);

        rightPanelLayout->addWidget(plainTextEdit);

        mainSplitter->addWidget(rightPanel);

        gridLayout->addWidget(mainSplitter, 1, 0, 1, 1);

        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1200, 25));
        menu = new QMenu(menubar);
        menu->setObjectName(QString::fromUtf8("menu"));
        menu_2 = new QMenu(menubar);
        menu_2->setObjectName(QString::fromUtf8("menu_2"));
        menu_3 = new QMenu(menubar);
        menu_3->setObjectName(QString::fromUtf8("menu_3"));
        menu_4 = new QMenu(menubar);
        menu_4->setObjectName(QString::fromUtf8("menu_4"));
        menu_5 = new QMenu(menubar);
        menu_5->setObjectName(QString::fromUtf8("menu_5"));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        MainWindow->setStatusBar(statusbar);

        menubar->addAction(menu->menuAction());
        menubar->addAction(menu_2->menuAction());
        menubar->addAction(menu_3->menuAction());
        menubar->addAction(menu_4->menuAction());
        menubar->addAction(menu_5->menuAction());
        menu->addAction(actionduqu);
        menu->addAction(actioncunchu);
        menu->addAction(setting);
        menu->addAction(actionyonghu);
        menu->addSeparator();
        menu->addAction(actiontuichu);
        menu_2->addAction(actionundo);
        menu_2->addAction(actionredo);
        menu_2->addAction(actionjump);
        menu_2->addAction(actiondelete);
        menu_2->addAction(actiontry);
        menu_3->addAction(actionjudgeWin);
        menu_3->addAction(actionjudgeSituation);
        menu_3->addAction(actionAIjudge);
        menu_3->addAction(actionAIAnalysis);
        menu_3->addSeparator();
        menu_3->addAction(actionnextStep);
        menu_3->addAction(actionxuandian);
        menu_3->addAction(actionfindDS);
        menu_3->addAction(deepsearch);
        menu_4->addAction(actionsearchStep);
        menu_4->addAction(setting);
        menu_5->addAction(action);
        menu_5->addSeparator();
        menu_5->addAction(actionguanyu);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        actionguanyu->setText(QCoreApplication::translate("MainWindow", "\345\205\263\344\272\216", nullptr));
        action->setText(QCoreApplication::translate("MainWindow", "\345\270\256\345\212\251\345\206\205\345\256\271", nullptr));
        actionduqu->setText(QCoreApplication::translate("MainWindow", "\350\257\273\345\217\226", nullptr));
        actioncunchu->setText(QCoreApplication::translate("MainWindow", "\345\255\230\345\202\250", nullptr));
        actiontuichu->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        actionyonghu->setText(QCoreApplication::translate("MainWindow", "\347\224\250\346\210\267", nullptr));
        actionundo->setText(QCoreApplication::translate("MainWindow", "\346\222\244\351\224\200", nullptr));
        actionredo->setText(QCoreApplication::translate("MainWindow", "\351\207\215\345\201\232", nullptr));
        actionjump->setText(QCoreApplication::translate("MainWindow", "\350\267\263\350\275\254", nullptr));
        actiondelete->setText(QCoreApplication::translate("MainWindow", "\345\210\240\351\231\244", nullptr));
#if QT_CONFIG(shortcut)
        actiondelete->setShortcut(QCoreApplication::translate("MainWindow", "Ctrl+D", nullptr));
#endif // QT_CONFIG(shortcut)
        actiontry->setText(QCoreApplication::translate("MainWindow", "\350\257\225\344\270\213", nullptr));
        actionsearchStep->setText(QCoreApplication::translate("MainWindow", "\350\256\276\347\275\256\346\220\234\347\264\242\346\255\245\346\225\260", nullptr));
        actionjudgeWin->setText(QCoreApplication::translate("MainWindow", "\345\210\244\345\256\232\350\203\234\350\264\237", nullptr));
        actionjudgeSituation->setText(QCoreApplication::translate("MainWindow", "\345\275\242\345\212\277\345\210\244\346\226\255", nullptr));
        actionAIAnalysis->setText(QCoreApplication::translate("MainWindow", "\346\231\272\350\203\275\345\210\206\346\236\220", nullptr));
        actionnextStep->setText(QCoreApplication::translate("MainWindow", "\345\256\232\345\274\217\344\270\213\344\270\200\346\255\245", nullptr));
        setting->setText(QCoreApplication::translate("MainWindow", "\350\256\276\347\275\256", nullptr));
        actionAIjudge->setText(QCoreApplication::translate("MainWindow", "\346\231\272\350\203\275\350\243\201\345\210\244", nullptr));
        actionxuandian->setText(QCoreApplication::translate("MainWindow", "\345\256\232\345\274\217\351\200\211\347\202\271", nullptr));
        actionfindDS->setText(QCoreApplication::translate("MainWindow", "\346\241\206\351\200\211\346\237\245\345\256\232\345\274\217", nullptr));
        deepsearch->setText(QCoreApplication::translate("MainWindow", "\351\271\260\347\234\274\345\210\206\346\236\220", nullptr));
#if QT_CONFIG(tooltip)
        deepsearch->setToolTip(QCoreApplication::translate("MainWindow", "\351\271\260\347\234\274\345\210\206\346\236\220", nullptr));
#endif // QT_CONFIG(tooltip)
        statusLabel->setText(QString());
        researchLabel->setText(QCoreApplication::translate("MainWindow", "\347\240\224\347\251\266", nullptr));
        storeBtn->setText(QCoreApplication::translate("MainWindow", "\345\255\230\345\202\250", nullptr));
        LoadBtn->setText(QCoreApplication::translate("MainWindow", "\350\257\273\345\217\226", nullptr));
        WinBtn->setText(QCoreApplication::translate("MainWindow", "\345\210\244\345\256\232\350\203\234\350\264\237", nullptr));
        toolButton_2->setText(QCoreApplication::translate("MainWindow", "\350\257\273\345\217\226\345\256\232\345\274\217", nullptr));
        toolButton_27->setText(QCoreApplication::translate("MainWindow", "\350\277\221\344\274\274\345\256\232\345\274\217", nullptr));
        toolButton_4->setText(QCoreApplication::translate("MainWindow", "\350\257\225\344\270\213", nullptr));
        clearBtn->setText(QCoreApplication::translate("MainWindow", "\346\270\205\347\251\272", nullptr));
#if QT_CONFIG(tooltip)
        toolButton->setToolTip(QCoreApplication::translate("MainWindow", "\344\273\205\346\270\205\347\251\272\345\275\242\345\212\277\345\210\244\346\226\255\346\256\213\344\275\231", nullptr));
#endif // QT_CONFIG(tooltip)
        toolButton->setText(QCoreApplication::translate("MainWindow", "reset", nullptr));
        judgeBtn->setText(QCoreApplication::translate("MainWindow", "\345\275\242\345\274\217\345\210\244\346\226\255", nullptr));
        AIJudge->setText(QCoreApplication::translate("MainWindow", "\346\231\272\350\203\275\350\243\201\345\210\244", nullptr));
        toolButton_11->setText(QCoreApplication::translate("MainWindow", "\346\231\272\350\203\275\345\210\206\346\236\220", nullptr));
        AIBtn->setText(QCoreApplication::translate("MainWindow", "AI", nullptr));
        AIPlayBtn->setText(QCoreApplication::translate("MainWindow", "AIplay", nullptr));
        addDSBtn->setText(QCoreApplication::translate("MainWindow", "\345\205\245\345\272\223", nullptr));
        matchLabel->setText(QCoreApplication::translate("MainWindow", "\346\257\224\350\265\233", nullptr));
        RetractPiece->setText(QCoreApplication::translate("MainWindow", "\346\202\224\346\243\213", nullptr));
        toolButton_8->setText(QCoreApplication::translate("MainWindow", "\345\222\214\346\243\213", nullptr));
        toolButton_19->setText(QCoreApplication::translate("MainWindow", "\345\201\234\344\270\200\346\211\213", nullptr));
        toolButton_9->setText(QCoreApplication::translate("MainWindow", "\351\200\200\345\207\272", nullptr));
        giveUpBtn->setText(QCoreApplication::translate("MainWindow", "\350\256\244\350\276\223", nullptr));
        pieceLabel->setText(QCoreApplication::translate("MainWindow", "\351\273\221\347\231\275", nullptr));
        toolButton_20->setText(QCoreApplication::translate("MainWindow", "\346\211\213\346\225\260", nullptr));
        toolButton_21->setText(QCoreApplication::translate("MainWindow", "\347\247\273\345\212\250", nullptr));
        toolButton_22->setText(QCoreApplication::translate("MainWindow", "\345\210\240\351\231\244", nullptr));
        stateLabel->setText(QCoreApplication::translate("MainWindow", "\347\212\266\346\200\201", nullptr));
        BAlwaysBtn->setText(QCoreApplication::translate("MainWindow", "\346\221\206\351\273\221", nullptr));
        WAlwaysBtn->setText(QCoreApplication::translate("MainWindow", "\346\221\206\347\231\275", nullptr));
        toolButton_25->setText(QCoreApplication::translate("MainWindow", "\344\272\244\346\233\277", nullptr));
        sliderLabel->setText(QCoreApplication::translate("MainWindow", "\350\277\233\345\272\246\346\235\241", nullptr));
        Begin->setText(QCoreApplication::translate("MainWindow", "|<", nullptr));
        leftFive->setText(QCoreApplication::translate("MainWindow", "<<", nullptr));
        leftOne->setText(QCoreApplication::translate("MainWindow", "<", nullptr));
        autoPlay->setText(QCoreApplication::translate("MainWindow", "\342\226\266", nullptr));
        rightOne->setText(QCoreApplication::translate("MainWindow", ">", nullptr));
        rightFive->setText(QCoreApplication::translate("MainWindow", ">>", nullptr));
        End->setText(QCoreApplication::translate("MainWindow", "|>", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "\350\267\263\350\275\254", nullptr));
        analyzePanel->setStyleSheet(QCoreApplication::translate("MainWindow", "border-right: 1px solid #555;", nullptr));
        winRateLabel->setText(QCoreApplication::translate("MainWindow", "\350\203\234\347\216\207", nullptr));
        winLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        terrLabel_name->setText(QCoreApplication::translate("MainWindow", "\347\233\256\346\225\260\345\267\256", nullptr));
        terrLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        calcLabel_name->setText(QCoreApplication::translate("MainWindow", "\350\256\241\347\256\227\351\207\217", nullptr));
        calcLabel->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        QTreeWidgetItem *___qtreewidgetitem = pieceTree->headerItem();
        ___qtreewidgetitem->setText(1, QCoreApplication::translate("MainWindow", "moveNum", nullptr));
        ___qtreewidgetitem->setText(0, QCoreApplication::translate("MainWindow", "point", nullptr));
        menu->setTitle(QCoreApplication::translate("MainWindow", "\346\226\207\344\273\266", nullptr));
        menu_2->setTitle(QCoreApplication::translate("MainWindow", "\347\274\226\350\276\221", nullptr));
        menu_3->setTitle(QCoreApplication::translate("MainWindow", "\345\267\245\345\205\267", nullptr));
        menu_4->setTitle(QCoreApplication::translate("MainWindow", "\351\200\211\351\241\271", nullptr));
        menu_5->setTitle(QCoreApplication::translate("MainWindow", "\345\270\256\345\212\251", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
