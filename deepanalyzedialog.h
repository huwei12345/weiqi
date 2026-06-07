#ifndef DEEPANALYZEDIALOG_H
#define DEEPANALYZEDIALOG_H

#include <QDialog>
#include <QList>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QChart>
#include <QtCharts/QCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLineSeries>
#include "kata.h"

QT_CHARTS_USE_NAMESPACE

namespace Ui {
class DeepAnalyzeDialog;
}

class GoBoardWidget;

class DeepAnalyzeDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DeepAnalyzeDialog(QWidget *parent = nullptr);
    ~DeepAnalyzeDialog();

    void setAnalysisData(const QList<MoveAnalysis>& analysis);
    void setGoBoardWidget(GoBoardWidget* widget) { goWidget = widget; }

private:
    void buildBlackTab();
    void buildWhiteTab();
    void buildWinRateChart();
    QChartView* createMoveQualityChart(int color);
    QChartView* createChoiceDistChart(int color);
    QString formatAgreement(int color);

    struct ColorStats {
        int brilliant = 0;
        int bad = 0;
        int normal = 0;
        int firstChoice = 0;
        int secondChoice = 0;
        int thirdChoice = 0;
        int otherChoice = 0;
        int totalMoves = 0;
    };

    ColorStats computeStats(int color);

    Ui::DeepAnalyzeDialog *ui;
    QList<MoveAnalysis> mAnalysis;
    GoBoardWidget* goWidget = nullptr;
};

#endif // DEEPANALYZEDIALOG_H
