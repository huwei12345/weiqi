#include "boardwidget.h"

#include <QPainter>
#include <cmath>

void GoBoardWidget::paintAIAnalyze(QPainter& painter, int gridSize) {
    QPen penold = painter.pen();
    int row = 0;
    int col = 0;
    int margin = 30;
    QBrush oldbrush = painter.brush();
    for (auto r : mCurrentAnalyze.infoMoveList) {
        if (r.order == 0) {
            QColor greenC(12, 223, 241, 128);
            QBrush brush(greenC);
            painter.setBrush(brush);
        }
        else {
            QColor greenC(0, 255, 0, 128);
            QBrush brush(greenC);
            painter.setBrush(brush);
        }
        int i = r.move.row;
        int j = r.move.col;
        painter.drawEllipse(margin + j * gridSize - whitePiece.width() / 2,
                       margin + i * gridSize - whitePiece.width() / 2, whitePiece.width(), whitePiece.width());

        QFont font = painter.font();
        font.setPointSize(8);
        font.setBold(true);
        painter.setFont(font);
        QPen pen;
        pen.setColor(Qt::black);
        if (i == 0) {
            pen.setColor(Qt::red);
        }
        painter.setPen(pen);
        row = margin + i * gridSize - 4;
        col = margin + j * gridSize - 13;
        QString text = QString::number(r.winrate * 100, 'f', 1);
        painter.drawText(col, row, text);

        text = QString::number(r.visits);
        row = row + 11;
        painter.drawText(col, row, text);

        text = QString::number(r.scoreMean, 'f', 1);
        row = row + 11;
        painter.drawText(col, row, text);
    }
    for (auto r : mCurrentAnalyze.infoMoveList) {
        if (hoverRow != -1 && hoverCol != -1 && isValid(hoverRow, hoverCol)) {
            if (r.move.col == hoverCol && r.move.row == hoverRow) {
                int color = currentPlayer;
                int cnt = 1;
                for (auto p : r.pv) {
                    if (color == 1) {
                        painter.drawPixmap(margin + p.col * gridSize - whitePiece.width() / 2,
                                       margin + p.row * gridSize - whitePiece.height() / 2,
                                       mVirWhitePiece);
                    }
                    else if (color == 0) {
                        painter.drawPixmap(margin + p.col * gridSize - blackPiece.width() / 2,
                                           margin + p.row * gridSize - blackPiece.height() / 2,
                                           mVirBlackPiece);
                    }
                    int row = margin + p.row * gridSize + 5;
                    int col = 0;
                    QString text = QString::number(cnt);
                    if (cnt < 10) {
                        col = margin + p.col * gridSize - 5;
                    }
                    else if (cnt >= 10 && cnt < 100) {
                        col = margin + p.col * gridSize - 10;
                    }
                    else if (cnt >= 100) {
                        col = margin + p.col * gridSize - 15;
                    }
                    QFont font = painter.font();
                    font.setPointSize(10);
                    font.setBold(true);
                    painter.setFont(font);
                    QPen pen;
                    if (color == 0) {
                        pen.setColor(Qt::white);
                    }
                    else {
                       pen.setColor(Qt::black);
                    }
                    painter.setPen(pen);
                    painter.drawText(col, row, text);

                    color = !color;
                    cnt++;
                }
            }
        }
    }
    painter.setPen(penold);
    painter.setBrush(oldbrush);
}

void GoBoardWidget::updateVirtualMoveLabel(QPainter& painter, int gridSize, std::vector<std::vector<Piece>>& virtualBoard) {
    QPen penold = painter.pen();
    int margin = 30;
    QString text;
    for (int i = 0; i < BOARDWIDTH; i++) {
        for (int j = 0; j < BOARDWIDTH; j++) {
            if (virtualBoard[i][j].color == 2) {
                continue;
            }
            int row = margin + i * gridSize + 5;
            int col = 0;
            text = QString::number(virtualBoard[i][j].moveNumber);
            if (virtualBoard[i][j].moveNumber < 10) {
                col = margin + j * gridSize - 5;
            }
            else if (virtualBoard[i][j].moveNumber >= 10 && virtualBoard[i][j].moveNumber < 100) {
                col = margin + j * gridSize - 10;
            }
            else if (virtualBoard[i][j].moveNumber >= 100) {
                col = margin + j * gridSize - 15;
            }
            QFont font = painter.font();
            font.setPointSize(10);
            font.setBold(true);
            painter.setFont(font);
            QPen pen;
            if (virtualBoard[i][j].color == 0) {
                pen.setColor(Qt::white);
            }
            else {
               pen.setColor(Qt::black);
            }
            if (i == 0) {
                pen.setColor(Qt::red);
            }
            painter.setPen(pen);
            painter.drawText(col, row, text);
        }
    }
    painter.setPen(penold);
}

void GoBoardWidget::updateMoveLabel(QPainter& painter, int gridSize) {
    if (historyNode == nullptr) {
        return;
    }
    int margin = 30;
    QString text;
    int count = 5;
    SGFTreeNode* node = historyNode.get();
    QPen penold = painter.pen();
    std::vector<SGFTreeNode*> showPieces;
    int lastMoveNum = INT_MAX;
    while (count > 0) {
        if (node == nullptr) {
            break;
        }
        if (lastMoveNum <= node->moveNum) {
            break;
        }
        else {
            lastMoveNum = node->moveNum;
        }
        showPieces.push_back(node);
        auto p = node->parent.lock();
        if (p == nullptr) {
            break;
        }
        node = p.get();
        count--;
    }
    std::set<std::pair<int, int>> st;
    for (int i = 0; i < (int)showPieces.size(); i++) {
        auto& p = showPieces[i];
        auto piece = p->move;
        if (st.count(std::make_pair(piece.row, piece.col))) {
            continue;
        }
        if (board[piece.row][piece.col].color == 2) {
            continue;
        }
        st.insert(std::make_pair(piece.row, piece.col));
        int row = margin + piece.row * gridSize + 5;
        int col = 0;
        text = QString::number(p->moveNum);
        if (p->moveNum < 10) {
            col = margin + piece.col * gridSize - 5;
        }
        else if (p->moveNum >= 10 && p->moveNum < 100) {
            col = margin + piece.col * gridSize - 10;
        }
        else if (p->moveNum >= 100) {
            col = margin + piece.col * gridSize - 15;
        }
        QFont font = painter.font();
        font.setPointSize(10);
        font.setBold(true);
        painter.setFont(font);
        QPen pen;
        if (piece.color == 0) {
            pen.setColor(Qt::white);
        }
        else {
           pen.setColor(Qt::black);
        }
        if (i == 0) {
            pen.setColor(Qt::red);
        }
        painter.setPen(pen);
        painter.drawText(col, row, text);
        count--;
    }
    painter.setPen(penold);
}

void GoBoardWidget::updateTrySeq(QPainter& painter, int gridSize) {
    QPen penold = painter.pen();
    int margin = 30;
    QString text;
    std::set<std::pair<int, int>> st;
    for (int i = seqIndex; i >= 0; i--) {
        int moveNum = i + 1;
        auto piece = mTryModeSeq[i];
        if (st.count(std::make_pair(piece.row, piece.col))) {
            continue;
        }
        if (board[piece.row][piece.col].color == 2 || piece.color == 2) {
            continue;
        }
        st.insert(std::make_pair(piece.row, piece.col));
        int row = margin + piece.row * gridSize + 5;
        int col = 0;
        text = QString::number(moveNum);
        if (moveNum < 10) {
            col = margin + piece.col * gridSize - 5;
        }
        else if (moveNum >= 10 && moveNum < 100) {
            col = margin + piece.col * gridSize - 10;
        }
        else if (moveNum >= 100) {
            col = margin + piece.col * gridSize - 15;
        }
        QFont font = painter.font();
        font.setPointSize(10);
        font.setBold(true);
        painter.setFont(font);
        QPen pen;
        if (piece.color == 0) {
            pen.setColor(Qt::white);
        }
        else {
           pen.setColor(Qt::black);
        }
        if (i == seqIndex) {
            pen.setColor(Qt::red);
        }
        painter.setPen(pen);
        painter.drawText(col, row, text);
    }
    painter.setPen(penold);
}

