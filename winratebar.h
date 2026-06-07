#ifndef WINRATEBAR_H
#define WINRATEBAR_H

#include <QWidget>
#include <QPainter>
#include <QSizePolicy>

class WinRateBar : public QWidget
{
    Q_OBJECT

public:
    WinRateBar(QWidget *parent = nullptr)
        : QWidget(parent), blackWinRate(50), whiteWinRate(50)
    {
        setMinimumHeight(28);
        setFixedHeight(32);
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
        int radius = 4;

        // 背景
        painter.setBrush(QColor(60, 63, 65));
        painter.setPen(QPen(QColor(85, 85, 85), 1));
        painter.drawRoundedRect(0, 0, w, h, radius, radius);

        float blackW = w * blackWinRate / 100.0f;
        float whiteW = w * whiteWinRate / 100.0f;

        // 黑棋区域
        if (blackW > 1) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(40, 40, 40));
            painter.drawRoundedRect(1, 1, (int)blackW - 1, h - 2, radius, radius);
            // 裁剪右半角为直角
            if (blackW < w - radius) {
                painter.drawRect((int)blackW - radius - 1, 1, radius + 1, h - 2);
            }
        }

        // 白棋区域
        if (whiteW > 1) {
            painter.setPen(Qt::NoPen);
            painter.setBrush(QColor(220, 220, 220));
            int startX = (int)blackW;
            if (startX < 1) startX = 1;
            painter.drawRoundedRect(startX, 1, (int)whiteW - 1, h - 2, radius, radius);
            // 裁剪左半角为直角
            if (startX > radius) {
                painter.drawRect(startX, 1, radius, h - 2);
            }
        }

        // 中间分隔线
        int sepX = (int)blackW;
        if (sepX > 2 && sepX < w - 2) {
            painter.setPen(QPen(QColor(150, 150, 150), 1));
            painter.drawLine(sepX, 2, sepX, h - 3);
        }

        // 百分比文字
        QFont font = painter.font();
        font.setPixelSize(12);
        font.setBold(true);
        painter.setFont(font);

        if (blackW > 40) {
            painter.setPen(Qt::white);
            QRect blackRect(4, 0, (int)blackW - 8, h);
            painter.drawText(blackRect, Qt::AlignCenter, QString::number(blackWinRate, 'f', 1) + "%");
        }
        if (whiteW > 40) {
            painter.setPen(QColor(40, 40, 40));
            QRect whiteRect((int)blackW + 4, 0, (int)whiteW - 8, h);
            painter.drawText(whiteRect, Qt::AlignCenter, QString::number(whiteWinRate, 'f', 1) + "%");
        }
    }

private:
    float blackWinRate;
    float whiteWinRate;
};

#endif // WINRATEBAR_H
