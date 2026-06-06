#include "deepanalyzedialog.h"

#include "ui_deepanalyzedialog.h"


DeepAnalyzeDialog::DeepAnalyzeDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::DeepAnalyzeDialog)
{
    ui->setupUi(this);
}

void DeepAnalyzeDialog::showAnalyzeResult(QList<MoveAnalysis> analysis)
{
    if (analysis.isEmpty()) {
        return;
    }

    // 统计黑棋和白棋的妙手、恶手、普通手
    int brilliant[2] = {0, 0};
    int bad[2] = {0, 0};
    int normal[2] = {0, 0};

    for (int i = 0; i < analysis.size() - 1; i++) {
        int color = analysis[i].color;
        double winRateDiff = analysis[i + 1].winRate - analysis[i].winRate;
        // 统一到当前方视角
        if (color != 0) {
            winRateDiff = -winRateDiff;
        }

        if (analysis[i].aiRank == 0) {
            brilliant[color]++;
        } else if (winRateDiff > 0.1) {
            brilliant[color]++;
        } else if (winRateDiff < -0.2) {
            bad[color]++;
        } else {
            normal[color]++;
        }
    }

    // 创建柱状图
    QBarSet *setBrilliant = new QBarSet("妙手");
    QBarSet *setBad = new QBarSet("恶手");
    QBarSet *setNormal = new QBarSet("普通");

    *setBrilliant << brilliant[0] << brilliant[1];
    *setBad << bad[0] << bad[1];
    *setNormal << normal[0] << normal[1];

    QBarSeries *series = new QBarSeries();
    series->append(setBrilliant);
    series->append(setBad);
    series->append(setNormal);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("棋局着法统计");

    QCategoryAxis *axisX = new QCategoryAxis();
    axisX->append("黑棋", 0);
    axisX->append("白棋", 1);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    int maxVal = qMax(qMax(brilliant[0], brilliant[1]), qMax(qMax(bad[0], bad[1]), qMax(normal[0], normal[1])));
    axisY->setRange(0, maxVal + 5);
    axisY->setTitleText("手数");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    ui->page->layout()->addWidget(chartView);
    chartView->show();
}


DeepAnalyzeDialog::~DeepAnalyzeDialog()
{
    delete ui;
}
