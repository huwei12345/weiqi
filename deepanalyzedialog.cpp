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
    int totalMoves[2] = {0, 0};
    int rank1Count[2] = {0, 0};
    int rank2Count[2] = {0, 0};
    int rank3Count[2] = {0, 0};
    int rankOtherCount[2] = {0, 0};

    for (int i = 0; i < analysis.size() - 1; i++) {
        int color = analysis[i].color;
        totalMoves[color]++;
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

        // AI 选点排名统计
        int rank = analysis[i].aiRank;
        if (rank == 0) rank1Count[color]++;
        else if (rank == 1) rank2Count[color]++;
        else if (rank == 2) rank3Count[color]++;
        else rankOtherCount[color]++;
    }

    // 为黑白双方生成统计文字和图表
    QWidget* containers[2] = {ui->blackChartContainer, ui->whiteChartContainer};
    QLabel* statsLabels[2] = {ui->blackStatsLabel, ui->whiteStatsLabel};
    const char* names[2] = {"黑棋", "白棋"};

    for (int c = 0; c < 2; c++) {
        int total = totalMoves[c];
        double agreement = total > 0 ? (double)rank1Count[c] / total * 100.0 : 0.0;

        QString stats = QString("<b>%1 统计</b><br>"
                                "总手数: %2<br>"
                                "妙手: %3 &nbsp; 普通: %4 &nbsp; 恶手: %5<br>"
                                "一选吻合: %6 (%7%)")
            .arg(names[c])
            .arg(total)
            .arg(brilliant[c])
            .arg(normal[c])
            .arg(bad[c])
            .arg(rank1Count[c])
            .arg(agreement, 0, 'f', 1);
        statsLabels[c]->setText(stats);

        // 柱状图：妙手、普通、恶手
        QBarSet *setBrilliant = new QBarSet("妙手");
        QBarSet *setNormal = new QBarSet("普通");
        QBarSet *setBad = new QBarSet("恶手");

        *setBrilliant << brilliant[c];
        *setNormal << normal[c];
        *setBad << bad[c];

        QBarSeries *series = new QBarSeries();
        series->append(setBrilliant);
        series->append(setNormal);
        series->append(setBad);

        QChart *chart = new QChart();
        chart->addSeries(series);
        chart->setTitle(QString("%1 着法质量").arg(names[c]));
        chart->setAnimationOptions(QChart::SeriesAnimations);
        chart->legend()->setAlignment(Qt::AlignBottom);

        QCategoryAxis *axisX = new QCategoryAxis();
        axisX->append(names[c], 0);
        chart->addAxis(axisX, Qt::AlignBottom);
        series->attachAxis(axisX);

        QValueAxis *axisY = new QValueAxis();
        int maxVal = qMax(qMax(brilliant[c], normal[c]), bad[c]);
        axisY->setRange(0, qMax(maxVal + 2, 5));
        axisY->setTitleText("手数");
        chart->addAxis(axisY, Qt::AlignLeft);
        series->attachAxis(axisY);

        QChartView *chartView = new QChartView(chart);
        chartView->setRenderHint(QPainter::Antialiasing);
        containers[c]->layout()->addWidget(chartView);
    }
}


DeepAnalyzeDialog::~DeepAnalyzeDialog()
{
    delete ui;
}
