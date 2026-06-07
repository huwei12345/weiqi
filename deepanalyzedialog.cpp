#include "deepanalyzedialog.h"
#include "ui_deepanalyzedialog.h"
#include "winrategraph.h"
#include "boardwidget.h"

DeepAnalyzeDialog::DeepAnalyzeDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DeepAnalyzeDialog)
{
    ui->setupUi(this);
}

DeepAnalyzeDialog::~DeepAnalyzeDialog()
{
    delete ui;
}

void DeepAnalyzeDialog::setAnalysisData(const QList<MoveAnalysis>& analysis)
{
    mAnalysis = analysis;
    qDebug() << "DeepAnalyzeDialog::setAnalysisData - 数据量:" << mAnalysis.size();
    if (mAnalysis.isEmpty()) {
        ui->blackAgreementLabel->setText("无分析数据");
        ui->whiteAgreementLabel->setText("无分析数据");
        return;
    }
    buildBlackTab();
    buildWhiteTab();
    buildWinRateChart();
    qDebug() << "DeepAnalyzeDialog::setAnalysisData - 图表构建完成";
}

DeepAnalyzeDialog::ColorStats DeepAnalyzeDialog::computeStats(int color)
{
    ColorStats stats;
    for (int i = 0; i < mAnalysis.size() - 1; i++) {
        if (mAnalysis[i].color != color) continue;

        stats.totalMoves++;
        double winRateDiff = mAnalysis[i + 1].winRate - mAnalysis[i].winRate;
        if (color != 0) winRateDiff = -winRateDiff;

        // AI 选择分布
        if (mAnalysis[i].aiRank == 0) {
            stats.firstChoice++;
            stats.brilliant++;
        } else if (mAnalysis[i].aiRank == 1) {
            stats.secondChoice++;
        } else if (mAnalysis[i].aiRank == 2) {
            stats.thirdChoice++;
        } else {
            stats.otherChoice++;
        }

        // 妙手/恶手（与 AI 选择分开统计）
        if (mAnalysis[i].aiRank != 0) {
            if (winRateDiff > 0.1) {
                stats.brilliant++;
            } else if (winRateDiff < -0.2) {
                stats.bad++;
            } else {
                stats.normal++;
            }
        }
    }
    return stats;
}

QChartView* DeepAnalyzeDialog::createMoveQualityChart(int color)
{
    ColorStats stats = computeStats(color);
    QString colorName = (color == 0) ? "黑棋" : "白棋";

    QBarSet *setBrilliant = new QBarSet("妙手");
    QBarSet *setBad = new QBarSet("恶手");
    QBarSet *setNormal = new QBarSet("普通");

    *setBrilliant << stats.brilliant;
    *setBad << stats.bad;
    *setNormal << stats.normal;

    // 设置颜色
    setBrilliant->setColor(QColor(76, 175, 80));
    setBad->setColor(QColor(244, 67, 54));
    setNormal->setColor(QColor(158, 158, 158));

    QBarSeries *series = new QBarSeries();
    series->append(setBrilliant);
    series->append(setBad);
    series->append(setNormal);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(colorName + " · 着法质量");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->setBackgroundBrush(QBrush(QColor(43, 43, 43)));
    chart->setTitleBrush(QBrush(QColor(212, 212, 212)));
    chart->legend()->setLabelColor(QColor(180, 180, 180));

    QCategoryAxis *axisX = new QCategoryAxis();
    axisX->append(colorName, 0);
    axisX->setLabelsColor(QColor(180, 180, 180));
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    int maxVal = qMax(stats.brilliant, qMax(stats.bad, stats.normal));
    axisY->setRange(0, maxVal + 2);
    axisY->setTitleText("手数");
    axisY->setLabelsColor(QColor(180, 180, 180));
    axisY->setTitleBrush(QBrush(QColor(180, 180, 180)));
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    return view;
}

QChartView* DeepAnalyzeDialog::createChoiceDistChart(int color)
{
    ColorStats stats = computeStats(color);
    QString colorName = (color == 0) ? "黑棋" : "白棋";

    QBarSet *set1st = new QBarSet("一选");
    QBarSet *set2nd = new QBarSet("二选");
    QBarSet *set3rd = new QBarSet("三选");
    QBarSet *setOther = new QBarSet("其他");

    *set1st << stats.firstChoice;
    *set2nd << stats.secondChoice;
    *set3rd << stats.thirdChoice;
    *setOther << stats.otherChoice;

    set1st->setColor(QColor(74, 158, 255));
    set2nd->setColor(QColor(100, 181, 246));
    set3rd->setColor(QColor(144, 202, 249));
    setOther->setColor(QColor(100, 100, 100));

    QBarSeries *series = new QBarSeries();
    series->append(set1st);
    series->append(set2nd);
    series->append(set3rd);
    series->append(setOther);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(colorName + " · AI 选择分布");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->setBackgroundBrush(QBrush(QColor(43, 43, 43)));
    chart->setTitleBrush(QBrush(QColor(212, 212, 212)));
    chart->legend()->setLabelColor(QColor(180, 180, 180));

    QCategoryAxis *axisX = new QCategoryAxis();
    axisX->append(colorName, 0);
    axisX->setLabelsColor(QColor(180, 180, 180));
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    int maxVal = qMax(qMax(stats.firstChoice, stats.secondChoice),
                      qMax(stats.thirdChoice, stats.otherChoice));
    axisY->setRange(0, maxVal + 2);
    axisY->setTitleText("手数");
    axisY->setLabelsColor(QColor(180, 180, 180));
    axisY->setTitleBrush(QBrush(QColor(180, 180, 180)));
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    return view;
}

QString DeepAnalyzeDialog::formatAgreement(int color)
{
    ColorStats stats = computeStats(color);
    if (stats.totalMoves == 0) return "";

    double firstRate = stats.firstChoice * 100.0 / stats.totalMoves;
    double top3Rate = (stats.firstChoice + stats.secondChoice + stats.thirdChoice) * 100.0 / stats.totalMoves;

    return QString("<span style='font-size:13px;'>"
                   "<b>AI 一选吻合度:</b> <span style='color:#4a9eff;'>%1%</span>　"
                   "<b>三选内吻合度:</b> <span style='color:#4a9eff;'>%2%</span>　"
                   "<b>总手数:</b> %3</span>")
        .arg(firstRate, 0, 'f', 1)
        .arg(top3Rate, 0, 'f', 1)
        .arg(stats.totalMoves);
}

void DeepAnalyzeDialog::buildBlackTab()
{
    // 清除旧内容（如果有）
    QLayoutItem* item;
    while ((item = ui->blackChartLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    ui->blackChartLayout->addWidget(createMoveQualityChart(0));
    ui->blackChartLayout->addWidget(createChoiceDistChart(0));
    ui->blackAgreementLabel->setText(formatAgreement(0));
}

void DeepAnalyzeDialog::buildWhiteTab()
{
    QLayoutItem* item;
    while ((item = ui->whiteChartLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    ui->whiteChartLayout->addWidget(createMoveQualityChart(1));
    ui->whiteChartLayout->addWidget(createChoiceDistChart(1));
    ui->whiteAgreementLabel->setText(formatAgreement(1));
}

void DeepAnalyzeDialog::buildWinRateChart()
{
    // 构建胜率 + 目数差折线图（黑方视角）
    QList<MoveAnalysis> blackView = mAnalysis;
    for (auto &r : blackView) {
        if (r.color != 0) {
            r.winRate = 1.0 - r.winRate;
            r.scoreLead = -r.scoreLead;
        }
        r.winRate *= 100.0;
    }

    QLineSeries *scoreSeries = new QLineSeries();
    QLineSeries *winRateSeries = new QLineSeries();
    scoreSeries->setName("目数差");
    winRateSeries->setName("胜率 (%)");

    for (int i = 0; i < blackView.size(); i++) {
        scoreSeries->append(i, blackView[i].scoreLead);
        winRateSeries->append(i, blackView[i].winRate);
    }

    scoreSeries->setColor(QColor(255, 152, 0));
    winRateSeries->setColor(QColor(74, 158, 255));

    QChart *chart = new QChart();
    chart->addSeries(scoreSeries);
    chart->addSeries(winRateSeries);
    chart->setTitle("全局走势（黑方视角）");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->setBackgroundBrush(QBrush(QColor(43, 43, 43)));
    chart->setTitleBrush(QBrush(QColor(212, 212, 212)));
    chart->legend()->setLabelColor(QColor(180, 180, 180));

    QValueAxis *axisX = new QValueAxis();
    axisX->setRange(0, blackView.size());
    axisX->setLabelFormat("%d");
    axisX->setTitleText("手数");
    axisX->setLabelsColor(QColor(180, 180, 180));
    axisX->setTitleBrush(QBrush(QColor(180, 180, 180)));
    chart->addAxis(axisX, Qt::AlignBottom);
    scoreSeries->attachAxis(axisX);
    winRateSeries->attachAxis(axisX);

    QValueAxis *axisY1 = new QValueAxis();
    axisY1->setRange(-50, 50);
    axisY1->setTitleText("目数差");
    axisY1->setLabelsColor(QColor(180, 180, 180));
    axisY1->setTitleBrush(QBrush(QColor(255, 152, 0)));
    chart->addAxis(axisY1, Qt::AlignLeft);
    scoreSeries->attachAxis(axisY1);

    QValueAxis *axisY2 = new QValueAxis();
    axisY2->setRange(0, 100);
    axisY2->setTitleText("胜率 (%)");
    axisY2->setLabelsColor(QColor(180, 180, 180));
    axisY2->setTitleBrush(QBrush(QColor(74, 158, 255)));
    chart->addAxis(axisY2, Qt::AlignRight);
    winRateSeries->attachAxis(axisY2);

    WinRateGraph *graph = new WinRateGraph(chart, goWidget);
    graph->series1 = scoreSeries;
    graph->series2 = winRateSeries;
    graph->setRenderHint(QPainter::Antialiasing);

    ui->winRateLayout->addWidget(graph);
}
