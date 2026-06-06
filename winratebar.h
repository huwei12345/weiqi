#ifndef WINRATEBAR_H
#define WINRATEBAR_H

#include <QObject>

#include <QWidget>
#include <QPainter>

class WinRateBar : public QWidget
{
    Q_OBJECT

public:
    WinRateBar(QWidget *parent = nullptr)
        : QWidget(parent), blackWinRate(50), whiteWinRate(50)
    {
        setMinimumSize(150, 30);
        setFixedHeight(40);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    }
    void setWinRate(float black, float white)
    {
        blackWinRate = black;
        whiteWinRate = white;
        repaint();
    }
protected:
    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event)
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);

        int w = width();
        int h = height();
        int blackW = w * blackWinRate / 100;

        // 绘制黑棋部分（左边）
        painter.setBrush(Qt::black);
        painter.setPen(Qt::NoPen);
        painter.drawRect(0, 0, blackW, h);

        // 绘制白棋部分（右边）
        painter.setBrush(Qt::white);
        painter.drawRect(blackW, 0, w - blackW, h);

        // 绘制百分比文字
        QFont font = painter.font();
        font.setPointSize(10);
        font.setBold(true);
        painter.setFont(font);

        QString blackText = QString::number(blackWinRate, 'f', 1) + "%";
        QString whiteText = QString::number(whiteWinRate, 'f', 1) + "%";

        // 黑色区域：白色文字
        if (blackW > 40) {
            painter.setPen(Qt::white);
            painter.drawText(0, 0, blackW, h, Qt::AlignCenter, blackText);
        }

        // 白色区域：黑色文字
        if (w - blackW > 40) {
            painter.setPen(Qt::black);
            painter.drawText(blackW, 0, w - blackW, h, Qt::AlignCenter, whiteText);
        }

        // 边框
        painter.setPen(Qt::gray);
        painter.setBrush(Qt::NoBrush);
        painter.drawRect(0, 0, w - 1, h - 1);
    }
private:
    float blackWinRate;
    float whiteWinRate;
};


#endif // WINRATEBAR_H
