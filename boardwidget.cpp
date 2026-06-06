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

void GoBoardWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event)
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    int boardSize = 19;
    int margin = 30;
    int gridSize = (width() - 2 * margin) / boardSize;

    // 绘制棋盘背景
    painter.fillRect(margin, margin, width() - 2 * margin, height() - 2 * margin, QColor(255, 223, 186));

    // 绘制棋盘线条
    QPen pen;
    pen.setColor(Qt::black);
    pen.setWidth(2);
    painter.setPen(pen);
    for (int i = 0; i < boardSize; ++i) {
        painter.drawLine(margin + gridSize * i, margin, margin + gridSize * i, height() - margin * 2 - 10);
        painter.drawLine(margin, margin + gridSize * i, width() - margin * 2 - 10, margin + gridSize * i);
    }

    // 标注棋盘线数字字母
    QFont font = painter.font();
    font.setPointSize(10);
    painter.setFont(font);
    for (int i = 0; i < boardSize; ++i) {
        int x = margin + gridSize * i + gridSize / 2 - 20;
        int y = margin - 10;
        painter.drawText(x, y, colToChar(i));
    }
    for (int i = 0; i < boardSize; ++i) {
        int x = margin - 25;
        int y = margin + gridSize * i + gridSize / 2 - 15;
        if (i >= 0)
            painter.drawText(x, y, QString::number(19 - i));
    }

    // 绘制AI分析
    paintAIAnalyze(painter, gridSize);

    // 绘制棋子
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            if (board[i][j].color == 1) {
                painter.drawPixmap(margin + j * gridSize - whitePiece.width() / 2,
                               margin + i * gridSize - whitePiece.height() / 2,
                               whitePiece);
            }
            else if (board[i][j].color == 0) {
                painter.drawPixmap(margin + j * gridSize - blackPiece.width() / 2,
                                   margin + i * gridSize - blackPiece.height() / 2,
                                   blackPiece);
            }
        }
    }

    // 跟新手数显示
    if (mShouShuState == SHOWSHOUSHU) {
        if (mTryMode == false) {
            updateMoveLabel(painter, gridSize);
        }
        else {
            updateTrySeq(painter, gridSize);
        }
    }

    for (auto p : filedLiberties) {
        painter.setBrush(QBrush(Qt::green));
        painter.drawRect(margin + p.second * gridSize - 6, margin + p.first * gridSize - 6, 12, 12);
    }

    // 绘制领地归属标记
    std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            if (indexMap[i][j] != nullptr && visited[i][j] == false) {
                auto liber = indexMap[i][j];
                if (liber->color == 2) {
                    for (auto p : liber->pieceFiled) {
                        visited[p.first][p.second] = true;
                        if (liber->belong == 0) {
                            painter.setBrush(QBrush(Qt::black));
                            painter.drawRect(margin + p.second * gridSize - 6, margin + p.first * gridSize - 6, 12, 12);
                        }
                        else if (liber->belong == 1) {
                            painter.setBrush(QBrush(Qt::white));
                            painter.drawRect(margin + p.second * gridSize - 6, margin + p.first * gridSize - 6, 12, 12);
                        }
                        else {
                            // 共有区域用黑白三角形表示
                            painter.setBrush(QBrush(Qt::black));
                            QPoint points1[3] = {
                                QPoint(margin + p.second * gridSize - 6, margin + p.first * gridSize - 6),
                                QPoint(margin + p.second * gridSize - 6, margin + p.first * gridSize + 6),
                                QPoint(margin + p.second * gridSize + 6, margin + p.first * gridSize + 6)
                            };
                            painter.drawPolygon(points1, 3);

                            painter.setBrush(QBrush(Qt::white));
                            QPoint points2[3] = {
                                QPoint(margin + p.second * gridSize + 6, margin + p.first * gridSize + 6),
                                QPoint(margin + p.second * gridSize - 6, margin + p.first * gridSize - 6),
                                QPoint(margin + p.second * gridSize + 6, margin + p.first * gridSize - 6)
                            };
                            painter.drawPolygon(points2, 3);
                        }
                    }
                }
            }
        }
    }

    // AI ownership 显示
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            if (ownership[i][j] == 0) {
                painter.setBrush(QBrush(Qt::yellow));
                painter.drawRect(margin + j * gridSize - 6, margin + i * gridSize - 6, 12, 12);
            }
            else if (ownership[i][j] == 1) {
                painter.setBrush(QBrush(Qt::gray));
                painter.drawRect(margin + j * gridSize - 6, margin + i * gridSize - 6, 12, 12);
            }
        }
    }

    // 将virtualBoard中的子以虚子显示
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            if (mVirtualBoard[i][j].color == 1) {
                painter.drawPixmap(margin + j * gridSize - whitePiece.width() / 2,
                               margin + i * gridSize - whitePiece.height() / 2,
                               mVirWhitePiece);
            }
            else if (mVirtualBoard[i][j].color == 0) {
                painter.drawPixmap(margin + j * gridSize - blackPiece.width() / 2,
                                   margin + i * gridSize - blackPiece.height() / 2,
                                   mVirBlackPiece);
            }
        }
    }
    updateVirtualMoveLabel(painter, gridSize, mVirtualBoard);

    // 终局判定结果绘制
    if (hasJudgeCalc) {
        for (int i = 0; i < 19; i++) {
            for (int j = 0; j < 19; j++) {
                if (judgeCalcBoard[i][j] == 0) {
                    painter.setBrush(QBrush(Qt::black));
                    painter.drawRect(margin + j * gridSize - 6, margin + i * gridSize - 6, 12, 12);
                }
                else if (judgeCalcBoard[i][j] == 1) {
                    painter.setBrush(QBrush(Qt::white));
                    painter.drawRect(margin + j * gridSize - 6, margin + i * gridSize - 6, 12, 12);
                }
            }
        }
    }

    // 鼠标悬浮位置预览
    if (!mTryMode) {
        if (hoverRow != -1 && hoverCol != -1 && isValid(hoverRow, hoverCol)) {
            if (currentPlayer == BLACK) {
                painter.setBrush(QBrush(Qt::black));
                painter.drawRect(margin + hoverCol * gridSize - 5, margin + hoverRow * gridSize - 5, 10, 10);
            }
            else {
                painter.setBrush(QBrush(Qt::white));
                painter.drawRect(margin + hoverCol * gridSize - 5, margin + hoverRow * gridSize - 5, 10, 10);
            }
        }
    }
    else {
        if (hoverRow != -1 && hoverCol != -1 && isValid(hoverRow, hoverCol)) {
            if (mTryColor == 0) {
                painter.setBrush(QBrush(Qt::black));
                painter.drawRect(margin + hoverCol * gridSize - 5, margin + hoverRow * gridSize - 5, 10, 10);
            }
            else {
                painter.setBrush(QBrush(Qt::white));
                painter.drawRect(margin + hoverCol * gridSize - 5, margin + hoverRow * gridSize - 5, 10, 10);
            }
        }
    }
}

void GoBoardWidget::onKeyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Z && event->modifiers() == Qt::ControlModifier) {
        undo();
    } else if (event->key() == Qt::Key_X && event->modifiers() == Qt::ControlModifier) {
        redo();
    } else if (event->key() == Qt::Key_E && event->modifiers() == Qt::ControlModifier) {
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        if (isOccupied(row, col)) {
            qDebug() << "not black";
            return;
        }
        qDebug() << showPiece(row, col, 2) << " is BEye ? " << isEye(row, col, 0);
        qDebug() << showPiece(row, col, 2) << " is WEye ? " << isEye(row, col, 1);
    } else if (event->key() == Qt::Key_R && event->modifiers() == Qt::ControlModifier) {
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        std::vector<std::vector<Piece>> ans;
        remember(board, row, col, currentPlayer, mStepN, ans);
    } else if (event->key() == Qt::Key_T && event->modifiers() == Qt::ControlModifier) {
        passOnePiece();
    } else if ((event->key() == Qt::Key_B || event->key() == Qt::Key_W) && event->modifiers() == Qt::ControlModifier) {
        if (!mTryMode) {
            qDebug() << "please open TryMode";
            return;
        }
        bool isBlack = (event->key() == Qt::Key_B);
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        if (!isValid(row, col)) {
            return;
        }
        if (isOccupied(row, col)) {
            return;
        }
        qDebug() << "putPiece " << showPiece(row, col, isBlack ? 0 : 1);
        putPieceTry(row, col, isBlack ? 0 : 1);
        if (seqIndex != -1 && seqIndex < (int)mTryModeSeq.size() - 1) {
            mTryModeSeq.erase(mTryModeSeq.begin() + seqIndex + 1, mTryModeSeq.end());
        }
        mTryModeSeq.emplace_back(row, col, isBlack ? 0 : 1);
        seqIndex++;
        while (!redoTryStack.empty()) {
            redoTryStack.pop();
        }
        undoTryStack.push(board);
        mTryMode = true;
        repaint();
    } else if (event->key() == Qt::Key_D && event->modifiers() == Qt::ControlModifier) {
        auto item = pieceTree->currentItem();
        if (item == nullptr) {
            return;
        }
        deleteSGFTreeItem(item);
        repaint();
    } else if (event->key() == Qt::Key_J && event->modifiers() == Qt::ControlModifier) {
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        closeVirtualStep();
        remember2(board, row, col, currentPlayer, mStepN, mVirtualAns);
        if (mVirtualAns.size() != 0) {
            mVirtualOpen = true;
            mVirtualMax = mVirtualAns.size();
            mVirtualIndex = (mVirtualIndex + 1) % mVirtualMax;
            showInVirtualPiece(mVirtualAns, mVirtualIndex);
            repaint();
            mVirtualRow = row;
            mVirtualCol = col;
            mVirtualColor = currentPlayer;
        }
    } else if (event->key() == Qt::Key_K && event->modifiers() == Qt::ControlModifier) {
        closeVirtualStep();
        repaint();
    } else if (event->key() == Qt::Key_L && event->modifiers() == Qt::ControlModifier) {
        if (mVirtualOpen) {
            mVirtualIndex = (mVirtualIndex + 1) % mVirtualMax;
            showInVirtualPiece(mVirtualAns, mVirtualIndex);
            repaint();
        }
    } else if (event->key() == Qt::Key_G && event->modifiers() == Qt::ControlModifier) {
        if (hasCalc == false) {
            calcGame(board, false);
            hasCalc = true;
        }
        else {
            hasCalc = false;
            clearCalcResult();
            return;
        }
        repaint();
    } else if (event->key() == Qt::Key_Y && event->modifiers() == Qt::ControlModifier) {
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        qDebug() << showPiece(row, col);
        std::shared_ptr<Filed> fd = indexMap[row][col];
        filedLiberties = fd->pieceFiled;
        if (fd) {
            if (aliveFiled.count(fd)) {
                qDebug() << "isAlive";
            }
            else {
                qDebug() << "no Alive";
            }
        }
        else {
            qDebug() << "error";
        }
    }
    else if (event->key() == Qt::Key_H && event->modifiers() == Qt::ControlModifier) {
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        if (board[row][col].color != 2) {
            qDebug() << canbeZhengzi(board, row, col);
        }
    } else if (event->key() == Qt::Key_M && event->modifiers() == Qt::ControlModifier) {
        int margin = 30;
        int gridSize = (width() - 2 * margin) / 19;
        QPoint mousePos = this->mapFromGlobal(QCursor::pos());
        int row = std::round((float)(mousePos.y() - margin) / (float)gridSize);
        int col = std::round((float)(mousePos.x() - margin) / (float)gridSize);
        std::vector<std::vector<Piece>> ans;
        remember3(board, row, col, currentPlayer, mStepN, ans);
    } else if (event->key() == Qt::Key_N && event->modifiers() == Qt::ControlModifier) {
        if (mVirtualOpen) {
            clearXuanDian();
        }
        else {
            showXuanDian();
        }
    } else if (event->key() == Qt::Key_I && event->modifiers() == Qt::ControlModifier) {
        if (mVirtualOpen) {
            clearXuanDian();
        }
        else {
            showXuanDianGraph();
        }
    }
}

void GoBoardWidget::calcGame(std::vector<std::vector<Piece>> & boarder, bool firstTime) {
    clearCalcResult();
    std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));

    // 获取所有的块：白棋块、黑棋块、气块
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            if (indexMap[i][j] == nullptr) {
                std::shared_ptr<Filed> fd = floodFill7(boarder, i, j);
                for (auto p : fd->pieceFiled) {
                    indexMap[p.first][p.second] = fd;
                }
                if (boarder[i][j].color == 0) {
                    blackFiled.push_back(fd);
                } else if (boarder[i][j].color == 1) {
                    whiteFiled.push_back(fd);
                } else {
                    spaceFiled.push_back(fd);
                }
            }
        }
    }

    // 获取棋块之间、棋块与周围气的关系
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            for (int k = 0; k < 4; k++) {
                int nx = i + dx[k];
                int ny = j + dy[k];
                if (isValid(nx, ny)) {
                    // 周围的气
                    if (boarder[i][j].color == 2 && boarder[nx][ny].color != 2) {
                        if (std::find(indexMap[nx][ny]->aceFiled.begin(), indexMap[nx][ny]->aceFiled.end(), indexMap[i][j]) == indexMap[nx][ny]->aceFiled.end()) {
                            indexMap[nx][ny]->aceFiled.push_back(indexMap[i][j]);
                        }
                    }
                    // 周围的区域
                    else if (boarder[i][j].color != 2 && boarder[nx][ny].color == 2) {
                        if (std::find(indexMap[nx][ny]->roundFiled.begin(), indexMap[nx][ny]->roundFiled.end(), indexMap[i][j]) == indexMap[nx][ny]->roundFiled.end()) {
                            indexMap[nx][ny]->roundFiled.push_back(indexMap[i][j]);
                        }
                    }
                    // 非同色相邻
                    else if (boarder[nx][ny].color + boarder[i][j].color == 1) {
                        if (std::find(indexMap[nx][ny]->neighborFiled.begin(), indexMap[nx][ny]->neighborFiled.end(), indexMap[i][j]) == indexMap[nx][ny]->neighborFiled.end()) {
                            indexMap[nx][ny]->neighborFiled.push_back(indexMap[i][j]);
                        }
                    }
                }
            }
        }
    }

    // 判断活棋，其他添加到未知列表fuzz
    for (auto p : blackFiled) {
        bool ret = isAlive(boarder, p);
        if (ret) {
            p->alived = true;
            aliveFiled.insert(p);
        }
        else {
            fuzzFiled.insert(p);
        }
    }
    for (auto p : whiteFiled) {
        bool ret = isAlive(boarder, p);
        if (ret) {
            p->alived = true;
            aliveFiled.insert(p);
        }
        else {
            fuzzFiled.insert(p);
        }
    }

    // 双活还是死棋判定
    int lastSize = -1;
    while (fuzzFiled.size() != 0 && lastSize != (int)fuzzFiled.size()) {
        lastSize = fuzzFiled.size();
        for (auto filed = fuzzFiled.begin(); filed != fuzzFiled.end(); ) {
            if ((*filed)->pieceFiled.size() == 1) {
                deadFiled.insert(*filed);
                (*filed)->clear();
                filed = fuzzFiled.erase(filed);
                continue;
            }
            else {
                std::vector<std::shared_ptr<Filed>> winResult;
                std::vector<std::shared_ptr<Filed>> loseResult;
                std::vector<std::shared_ptr<Filed>> balanceResult;
                isShuanghuoOrDead(boarder, *filed, winResult, loseResult, balanceResult);
                if (winResult.size() != 0) {
                    for (auto t : winResult) {
                        fuzzFiled.erase(t);
                        aliveFiled.insert(t);
                    }
                }
                if (loseResult.size() != 0) {
                    for (auto t : loseResult) {
                        fuzzFiled.erase(t);
                        deadFiled.insert(t);
                    }
                }
                if (balanceResult.size() != 0) {
                    // 将二者的公气标注为平分
                }
                if (winResult.size() != 0 || loseResult.size() != 0) {
                    break;
                }
                if (winResult.size() == 0 && loseResult.size() == 0 && balanceResult.size() == 0) {
                    filed++;
                }
            }
        }
    }

    // 活棋周围被完全包围的空格归属
    for (auto r : aliveFiled) {
        int color = r->color;
        for (auto ace : r->aceFiled) {
            if (surround(boarder, color, ace)) {
                ace->belong = r->color;
            }
        }
    }

    qDebug() << "Calc Over : lastSize " << lastSize;
    if (lastSize == 0) {
        return;
    }

    // 筛掉死棋，重新计算
    std::vector<std::vector<Piece>> newBoard = boarder;
    for (auto r : deadFiled) {
        for (auto x : r->pieceFiled) {
            newBoard[x.first][x.second].color = 2;
        }
    }
    if (firstTime == false) {
        calcGame(newBoard, true);
    }
}

bool GoBoardWidget::bfs(int x, int y, int color, std::set<std::pair<int, int>>& group, std::set<std::pair<int, int>>& liberties, std::set<std::pair<int, int>>& eyes) {
    std::queue<std::pair<int, int>> q;
    q.push({x, y});
    group.insert({x, y});

    while (!q.empty()) {
        std::pair<int, int> p = q.front();
        q.pop();
        bool isSpace = board[p.first][p.second].color == 2 ? true : false;
        if (!isSpace) {
            for (int i = 0; i < 4; i++) {
                int nx = p.first + dx[i];
                int ny = p.second + dy[i];
                if (!isValid(nx, ny)) continue;
                if (board[nx][ny].color == color && group.find({nx, ny}) == group.end()) {
                    group.insert({nx, ny});
                    q.push({nx, ny});
                } else if (board[nx][ny].color == 2 && liberties.find({nx, ny}) == liberties.end()) {
                    liberties.insert({nx, ny});
                    q.push({nx, ny});
                } else if (board[nx][ny].color != color) {
                    continue;
                }
            }
        }
        else {
            // 空格：考虑虎口连接
            int hukou = 0;
            for (int i = 0; i < 4; i++) {
                int nx = p.first + dx[i];
                int ny = p.second + dy[i];
                if (!isValid(nx, ny)) continue;
                if (board[nx][ny].color == color) {
                    hukou++;
                }
            }
            if (hukou >= 3) {
                for (int i = 0; i < 4; i++) {
                    int nx = p.first + dx[i];
                    int ny = p.second + dy[i];
                    if (!isValid(nx, ny)) continue;
                    if (board[nx][ny].color == color && group.find({nx, ny}) == group.end()) {
                        q.push({nx, ny});
                        group.insert({nx, ny});
                    }
                }
            }
        }
    }

    // 判断是否有眼
    std::vector<std::vector<int>> book(19, std::vector<int>(19, 0));
    int maxEyeSize = 0;
    for (auto& liberty : liberties) {
        int ex = liberty.first;
        int ey = liberty.second;
        if (book[ex][ey] == 1) continue;
        std::queue<std::pair<int, int>> que;
        int eyeSize = 0;
        book[ex][ey] = 1;
        que.push({ex, ey});
        bool isEyes = false;
        while (!que.empty()) {
            auto p = que.front();
            que.pop();
            int tx = p.first;
            int ty = p.second;
            for (int i = 0; i < 4; i++) {
                int rx = tx + dx[i];
                int ry = ty + dy[i];
                if (isValid(rx, ry) && liberties.find({rx, ry}) != liberties.end() && book[rx][ry] == 0) {
                    book[rx][ry] = 1;
                    que.push({rx, ry});
                }
            }
            if (isEye(tx, ty, color)) {
                isEyes = true;
                eyeSize++;
                ex = tx;
                ey = ty;
            }
        }
        if (isEyes) eyes.insert({ex, ey});
        maxEyeSize = std::max(maxEyeSize, eyeSize);
    }
    for (auto r : eyes) {
        qDebug() << "eye " << showPiece(r.first, r.second, 2);
    }
    qDebug() << "eysNum " << eyes.size() << " maxEyeSize = " << maxEyeSize;
    return (eyes.size() >= 2 || maxEyeSize >= 5);
}

bool GoBoardWidget::showSGF(std::shared_ptr<SGFTreeNode> node, QTreeWidgetItem* parent, int compress, bool isBranch) {
    if (node == root && node != nullptr) {
        bool flag = false;
        for (auto p : root->branches) {
            auto oldBorder = board;
            auto oldHistoryNode = historyNode;
            if (flag == false) {
                if (root->branches.size() <= 1) {
                    showSGF(p, nullptr, 0, 0);
                }
                else {
                    showSGF(p, nullptr, 1, 0);
                }
                flag = true;
            }
            else {
                showSGF(p, nullptr, 1, 1);
            }
            board = oldBorder;
            historyNode = oldHistoryNode;
        }
        return true;
    }
    QTreeWidgetItem* item = nullptr;

    if (compress == 1) {
        Piece& piece = node->move;
        putPiece(node, isBranch, board);
        item = new QTreeWidgetItem;
        QString str = colToChar(piece.col) + QString::number(19 - piece.row) + " " + (piece.color == 0 ? "B" : "W");
        QString str2 = QString::number(node->moveNum) + "  ";
        item->setText(0, str);
        item->setText(1, str2);
        treeItemMap[node] = item;
        TreeData data;
        data.node = node;
        data.index = node->moveNum;
        QVariant variant = QVariant::fromValue(data);
        item->setData(0, 1, variant);
        if (parent == nullptr) {
            pieceTree->addTopLevelItem(item);
        }
        else {
            parent->addChild(item);
        }
        if (node->branches.size() == 0) {
            return true;
        }
        else if (node->branches.size() == 1) {
            showSGF(node->branches[0], item, 0, 0);
        }
        else {
            for (int i = 0; i < (int)node->branches.size(); i++) {
                auto oldBorder = board;
                auto oldHistoryNode = historyNode;
                if (i == 0)
                    showSGF(node->branches[i], item, 1, 0);
                else
                    showSGF(node->branches[i], item, 1, 1);
                board = oldBorder;
                historyNode = oldHistoryNode;
            }
        }
    }
    else {
        while (1) {
            Piece& piece = node->move;
            putPiece(node, isBranch, board);
            item = new QTreeWidgetItem;
            QString str = colToChar(piece.col) + QString::number(19 - piece.row) + " " + (piece.color == 0 ? "B" : "W");
            QString str2 = QString::number(node->moveNum) + "  ";
            item->setText(0, str);
            item->setText(1, str2);
            treeItemMap[node] = item;
            TreeData data;
            data.node = node;
            data.index = node->moveNum;
            QVariant variant = QVariant::fromValue(data);
            item->setData(0, 1, variant);
            if (parent == nullptr)
                pieceTree->addTopLevelItem(item);
            else
                parent->addChild(item);
            if (node->branches.size() == 0) {
                break;
            }
            else if (node->branches.size() == 1) {
                node = node->branches[0];
                continue;
            }
            else {
                for (int i = 1; i < (int)node->branches.size(); i++) {
                    auto oldBorder = board;
                    auto oldHistoryNode = historyNode;
                    showSGF(node->branches[i], item, 1, 1);
                    board = oldBorder;
                    historyNode = oldHistoryNode;
                }
                showSGF(node->branches[0], parent, 0, 0);
                break;
            }
        }
    }
    return true;
}

bool GoBoardWidget::isEye(std::vector<std::vector<Piece>> & boarder, int x, int y, int color) {
    if (boarder[x][y].color != 2) {
        return false;
    }
    int spaceAce = getAceOfPoint(boarder, x, y, boarder[x][y].color);
    if (spaceAce == 1) {
        return judgeOneSpaceIsEye(boarder, x, y, color);
    }
    auto filed = floodFill7(boarder, x, y);
    if (spaceAce == 2) {
        for (auto x : filed->pieceFiled) {
            if (inCorner(x.first, x.second)) {
                return judgeTwoSpaceInCornerIsEye(boarder, filed, color);
            }
        }
        for (auto x : filed->pieceFiled) {
            if (inEdge(x.first, x.second)) {
                return judgeTwoSpaceInEdgeIsEye(boarder, filed, color);
            }
        }
        return judgeTwoSpaceInCenterIsEye(boarder, filed, color);
    }
    else if (spaceAce == 3) {
        for (auto x : filed->pieceFiled) {
            if (inCorner(x.first, x.second)) {
                return judgeThreeSpaceInCornerIsEye(boarder, filed, color);
            }
        }
        for (auto x : filed->pieceFiled) {
            if (inEdge(x.first, x.second)) {
                return judgeThreeSpaceInEdgeIsEye(boarder, filed, color);
            }
        }
        return judgeThreeSpaceInCenterIsEye(boarder, filed, color);
    }
    else if (spaceAce == 4) {
        for (auto x : filed->pieceFiled) {
            if (inCorner(x.first, x.second)) {
                return judgeFourSpaceInCornerIsEye(boarder, filed, color);
            }
        }
        for (auto x : filed->pieceFiled) {
            if (inEdge(x.first, x.second)) {
                return judgeFourSpaceInEdgeIsEye(boarder, filed, color);
            }
        }
        return judgeFourSpaceInCenterIsEye(boarder, filed, color);
    }
    else if (spaceAce >= 5) {
        bool ret = judgeFiveOrMoreSpaceInCenterIsEye(boarder, filed, color);
        if (ret) {
            return ret;
        }
        else {
            int cur = 0;
            int other = 0;
            for (auto p : filed->pieceFiled) {
                if (judgeOneSpaceIsEye(boarder, p.first, p.second, color)) {
                    cur++;
                }
                if (judgeOneSpaceIsEye(boarder, p.first, p.second, !color)) {
                    other++;
                }
            }
            if (cur > 0 && other == 0) {
                return true;
            }
        }
    }
    return false;
}

bool GoBoardWidget::canbeZhengzi(int row, int col, int color, std::vector<std::vector<Piece>> & boarder) {
    bool b[4] = {0};
    std::vector<std::vector<Piece>> oldBod = boarder;
    for (int i = 0; i < 4; i++) {
        int nx = row + dx[i];
        int ny = col + dy[i];
        if (!isValid(nx, ny)) continue;
        if (boarder[nx][ny].color == 2) {
            if (checkAllowPut(nx, ny, !color, boarder)) {
                putPiece(nx, ny, !color, boarder);
            }
            else {
                b[i] = false;
                boarder = oldBod;
                continue;
            }
            if (getAceOfPoint(boarder, nx, ny, !color) == 1) {
                // 落子之后只有1气，会被提掉
            }
            // 逃跑一步
            int j = 0;
            for (j = 0; j < 4; j++) {
                if (!isValid(row + dx[j], col + dy[j])) continue;
                if (boarder[row + dx[j]][col + dy[j]].color == 2) break;
            }
            if (j == 4) {
                boarder = oldBod;
                continue;
            }
            putPiece(row + dx[j], col + dy[j], color, boarder);
            if (getAceOfPoint(boarder, row, col, color) <= 1) {
                return true;
            }
            else if (getAceOfPoint(boarder, row, col, color) >= 3) {
                boarder = oldBod;
                continue;
            }

            bool fgg = false;
            for (int k = 0; k < 4; k++) {
                int rx = row + dx[j] + dx[k];
                int ry = col + dy[j] + dy[k];
                if (!isValid(rx, ry)) continue;
                if (getAceOfPoint(boarder, rx, ry, !color) <= 1) {
                    fgg = true;
                }
            }
            if (fgg) {
                boarder = oldBod;
                continue;
            }
            b[i] = canbeZhengzi(row + dx[j], col + dy[j], color, boarder);
            if (b[i] == true) return true;
            boarder = oldBod;
        }
    }
    return b[0] || b[1] || b[2] || b[3];
}

bool GoBoardWidget::floodFill4(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties) {
    std::stack<std::pair<int, int>> stack;
    stack.push({x, y});
    int color = board[x][y].color;
    visited[x][y] = true;
    bool isBordered = true;
    std::vector<std::vector<bool>> Spacevisited(HEIGHT, std::vector<bool>(WIDTH, false));
    std::vector<std::vector<bool>> Othervisited(HEIGHT, std::vector<bool>(WIDTH, false));
    while (!stack.empty()) {
        std::pair<int, int> pos = stack.top();
        stack.pop();
        liberties.insert({pos.first, pos.second});
        for (int i = 0; i < 4; i++) {
            int newX = pos.first + dx[i], newY = pos.second + dy[i];
            if (isValid(newX, newY)) {
                if (board[newX][newY].color == color && visited[newX][newY] == false) {
                    stack.push({newX, newY});
                    visited[newX][newY] = true;
                    territory[color]++;
                } else if (board[newX][newY].color == !color) {
                    if (Othervisited[newX][newY] == true) continue;
                    Othervisited[newX][newY] = true;
                    territory[!color]++;
                    int ace = getAceOfPoint(board, newX, newY, !color);
                    if (ace == 1) {
                        for (int i = 0; i < 4; i++) {
                           int nx = newX + dx[i];
                           int ny = newY + dy[i];
                           if (!isValid(nx, ny)) continue;
                           if (board[nx][ny].color == color && visited[nx][ny] == false) {
                               stack.push({nx, ny});
                               visited[nx][ny] = true;
                           }
                        }
                    }
                    if (ace == 2) {
                        if (canbeZhengzi(newX, newY, !color, board)) {
                            for (int i = 0; i < 4; i++) {
                               int nx = newX + dx[i];
                               int ny = newY + dy[i];
                               if (!isValid(nx, ny)) continue;
                               if (board[nx][ny].color == color && visited[nx][ny] == false) {
                                   stack.push({nx, ny});
                                   visited[nx][ny] = true;
                               }
                            }
                        }
                    }
                } else if (board[newX][newY].color == 2) {
                    if (Spacevisited[newX][newY] == true) continue;
                    Spacevisited[newX][newY] = true;
                    for (int i = 0; i < 4; i++) {
                       int nx = newX + dx[i];
                       int ny = newY + dy[i];
                       if (!isValid(nx, ny)) continue;
                       if (board[nx][ny].color == color && visited[nx][ny] == false) {
                           stack.push({nx, ny});
                           visited[nx][ny] = true;
                       }
                    }
                }
            }
        }
    }
    return isBordered;
}

std::shared_ptr<GoBoardWidget::Filed> GoBoardWidget::floodFill7(std::vector<std::vector<Piece>> & boarder, int x, int y) {
    std::stack<std::pair<int, int>> stack;
    if (indexMap[x][y] != nullptr) {
        return indexMap[x][y];
    }
    std::shared_ptr<Filed> filed = std::make_shared<Filed>();
    stack.push({x, y});
    int color = boarder[x][y].color;
    filed->row = x; filed->col = y; filed->color = color;
    std::set<std::pair<int, int>> liberties;
    std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));
    while (!stack.empty()) {
        std::pair<int, int> pos = stack.top();
        stack.pop();
        liberties.insert({pos.first, pos.second});
        for (int i = 0; i < 4; i++) {
            int newX = pos.first + dx[i], newY = pos.second + dy[i];
            if (isValid(newX, newY)) {
                if (visited[newX][newY] == true) continue;
                visited[newX][newY] = true;
                if (boarder[newX][newY].color == color) {
                    stack.push({newX, newY});
                }
                // 非空格点：斜对角连接
                if (color != 2 && boarder[newX][newY].color == 2) {
                    for (int i = 0; i < 4; i++) {
                       int nx = newX + dx[i];
                       int ny = newY + dy[i];
                       if (!isValid(nx, ny)) continue;
                       if (boarder[nx][ny].color == color && visited[nx][ny] == false) {
                           stack.push({nx, ny});
                           visited[nx][ny] = true;
                       }
                    }
                }
                // 非空格点：被异色卡住，判断是否能征死
                else if (color != 2 && boarder[newX][newY].color == !color) {
                    int ace = getAceOfPoint(boarder, newX, newY, !color);
                    if (ace == 1) {
                        for (int i = 0; i < 4; i++) {
                           int nx = newX + dx[i];
                           int ny = newY + dy[i];
                           if (!isValid(nx, ny)) continue;
                           if (boarder[nx][ny].color == color && visited[nx][ny] == false) {
                               stack.push({nx, ny});
                               visited[nx][ny] = true;
                           }
                        }
                    }
                    if (ace == 2) {
                        if (canbeZhengzi(boarder, newX, newY)) {
                            for (int i = 0; i < 4; i++) {
                               int nx = newX + dx[i];
                               int ny = newY + dy[i];
                               if (!isValid(nx, ny)) continue;
                               if (boarder[nx][ny].color == color && visited[nx][ny] == false) {
                                   stack.push({nx, ny});
                                   visited[nx][ny] = true;
                               }
                            }
                        }
                    }
                }
            }
        }
    }
    filed->pieceFiled = liberties;
    return filed;
}

void GoBoardWidget::showTreeItem(std::shared_ptr<SGFTreeNode> node) {
    auto item = makeTreeItem(node);
    auto parent = node->parent.lock();
    if (parent == nullptr) return;
    QTreeWidgetItem* parentItem = treeItemMap[parent];

    if (parent == root) {
        if (parent->branches.size() == 1) {
            pieceTree->addTopLevelItem(item);
        }
        else if (parent->branches.size() == 2) {
            treeCompress(root, nullptr);
            pieceTree->addTopLevelItem(item);
        }
        else {
            pieceTree->addTopLevelItem(item);
        }
        pieceTree->setCurrentItem(item);
        return;
    }

    if (parent->branches.size() == 1) {
        auto grandpa = parent->parent.lock();
        if (grandpa == nullptr || grandpa->branches.size() == 1) {
            QTreeWidgetItem* grandpaItem = parentItem->parent();
            if (grandpaItem == nullptr) {
                pieceTree->addTopLevelItem(item);
            }
            else {
                grandpaItem->addChild(item);
            }
        }
        else {
            parentItem->addChild(item);
        }
    }
    else if (parent->branches.size() == 2) {
        if (parentItem->childCount() == 0) {
            parentItem->addChild(item);
        }
        else {
            compress(parent->branches[0]);
            parentItem->addChild(item);
        }
    }
    else {
        parentItem->addChild(item);
    }
    pieceTree->setCurrentItem(item);
}

void GoBoardWidget::getGameResult() {
    calcGame(board, false);
    double blackPiece = 0, whitePiece = 0;
    double blackSpace = 0, whiteSpace = 0;
    double blackScore = 0, whiteScore = 0;
    for (auto r : spaceFiled) {
        if (r->color != 2) continue;
        if (r->belong == 0) {
            blackSpace += r->pieceFiled.size();
        }
        else if (r->belong == 1) {
            whiteSpace += r->pieceFiled.size();
        }
        else {
            blackSpace += (double)r->pieceFiled.size() / 2.0;
            whiteSpace += (double)r->pieceFiled.size() / 2.0;
        }
    }
    for (auto r : blackFiled) blackPiece += r->pieceFiled.size();
    for (auto r : whiteFiled) whitePiece += r->pieceFiled.size();
    blackScore = blackSpace + blackPiece;
    whiteScore = whiteSpace + whitePiece;
    qDebug() << "blackSpace " << blackSpace << " blackPiece " << blackPiece << " blackScore " << blackScore << "finalScore" << blackScore - mSetting.komi / 2.0;
    qDebug() << "whiteSpace " << whiteSpace << " whitePiece " << whitePiece << " whiteScore " << whiteScore << "finalScore" << whiteScore + mSetting.komi / 2.0;
    if (std::abs((blackScore - mSetting.komi / 2.0) - (whiteScore + mSetting.komi / 2.0)) < 0.001) {
        qDebug() << "All Win! " << blackScore - mSetting.komi / 2.0;
    }
    else if (blackScore - mSetting.komi / 2.0 > whiteScore + mSetting.komi / 2.0) {
        qDebug() << "Black Win! " << (blackScore - whiteScore - mSetting.komi) / 2.0 << " zi";
    }
    else {
        qDebug() << "White Win! " << (whiteScore - blackScore + mSetting.komi) / 2.0 << " zi";
    }
}

std::pair<int, int> GoBoardWidget::calculateScore2(int index) {
    if (index == 0) {
        whiteLiberties.clear();
        blackLiberties.clear();
        repaint();
        return {0, 0};
    }
    int blackScore = 0, whiteScore = 0;
    std::set<std::pair<int, int>> visited;
    blackLiberties.clear();
    whiteLiberties.clear();
    for (int i = 0; i < BOARDWIDTH; i++) {
        for (int j = 0; j < BOARDWIDTH; j++) {
            if (board[i][j].color != 2 && visited.find({i, j}) == visited.end()) {
                int color = board[i][j].color;
                std::set<std::pair<int, int>> group;
                std::set<std::pair<int, int>> liberties;
                std::set<std::pair<int, int>> eyes;
                bfs(i, j, color, group, liberties, eyes);
                for (const auto& p : group) visited.insert(p);
                if (eyes.size() >= 2) {
                    if (color == 1) {
                        blackScore += liberties.size();
                    } else {
                        whiteScore += liberties.size();
                    }
                } else {
                    if (color == 1) {
                        whiteScore += group.size();
                    } else {
                        blackScore += group.size();
                    }
                }
                for (auto &liber : liberties) {
                    if (color == 0) blackLiberties.push_back(liber);
                    else whiteLiberties.push_back(liber);
                }
            }
        }
    }
    repaint();
    return {blackScore, whiteScore};
}

// 单空眼位判断：检查8方位，角上需3/3同色/空，边上需5/5，中腹需4正位同色且7/8同色/空
bool GoBoardWidget::judgeOneSpaceIsEye(std::vector<std::vector<Piece>> &boarder, int x, int y, int color) {
    int rx[8] {1,-1,0,0,  1,1,-1,-1};
    int ry[8] {0,0,1,-1,  1,-1,1,-1};
    int qutorNum = 0;
    int allqutorNum = 0;
    int orthogonalityNum = 0;
    for (int i = 0; i < 8; i++) {
        int nx = x + rx[i];
        int ny = y + ry[i];
        if (isValid(nx, ny)) {
            allqutorNum++;
            if (boarder[nx][ny].color == 2 || boarder[nx][ny].color == color) {
                qutorNum++;
                if (i < 4 && boarder[nx][ny].color == color) {
                    orthogonalityNum++;
                }
            }
        }
    }
    if (allqutorNum == 3) {
        return qutorNum >= 3;
    }
    else if (allqutorNum == 5) {
        return qutorNum >= 5;
    }
    else if (allqutorNum == 8) {
        return orthogonalityNum == 4 && qutorNum >= 7;
    }
    return false;
}

// 边上2空眼位判断：平躺时基准4位同色且两斜不全异色；竖时基准5位同色即后手眼
bool GoBoardWidget::judgeTwoSpaceInEdgeIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
    std::vector<Piece> ans;
    getAllNeighbor(boarder, filed, ans);
    for (auto r : ans) {
        if (r.color != color) {
            return false;
        }
    }
    auto st = filed->pieceFiled;
    for (auto r : st) {
        if (!inEdge(r.first, r.second)) {
            return true;
        }
    }
    std::vector<Piece> obAns;
    getObliqueNeighbor(boarder, filed, ans, obAns);
    if (obAns.size() != 2) {
        return true;
    }
    for (auto x : obAns) {
        if (x.color == color) {
            return true;
        }
    }
    return false;
}

// 角上3空眼位：平的一定是眼；非平的不能有2个斜都是异色
bool GoBoardWidget::judgeThreeSpaceInCornerIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
    std::vector<Piece> pieceList;
    for (auto r : filed->pieceFiled) {
        Piece piece;
        piece.row = r.first; piece.col = r.second; piece.color = boarder[r.first][r.second].color;
        pieceList.push_back(piece);
    }
    if (pieceList.size() != 3) {
        qDebug() << "Errorlllllll";
        return false;
    }
    int type = -1;
    if ((pieceList[0].row == pieceList[1].row && pieceList[1].row == pieceList[2].row)
            || (pieceList[0].col == pieceList[1].col && pieceList[1].col == pieceList[2].col)) {
        type = 1;
    }
    std::vector<Piece> neighbor;
    getAllNeighbor(boarder, filed, neighbor);
    size_t i = 0;
    for (i = 0; i < neighbor.size(); i++) {
        if (neighbor[i].color != color) {
            break;
        }
    }
    if (i >= neighbor.size()) {
        if (type == 1) {
            return true;
        }
    }
    else {
        return false;
    }

    std::vector<Piece> obAns;
    getObliqueNeighbor(boarder, filed, neighbor, obAns);
    if (obAns.size() != 2) {
        return true;
    }
    for (auto x : obAns) {
        if (x.color == color) {
            return true;
        }
    }
    return false;
}

// 边上3空眼位：平躺时两斜不全异色；竖三角一定是眼；横折三角三斜不全异色
bool GoBoardWidget::judgeThreeSpaceInEdgeIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
    std::vector<Piece> pieceList;
    for (auto r : filed->pieceFiled) {
        Piece piece;
        piece.row = r.first; piece.col = r.second; piece.color = boarder[r.first][r.second].color;
        pieceList.push_back(piece);
    }
    if (pieceList.size() != 3) {
        qDebug() << "Errorlllllll";
        return false;
    }
    int type = -1;
    if ((pieceList[0].row == pieceList[1].row && pieceList[1].row == pieceList[2].row)
            || (pieceList[0].col == pieceList[1].col && pieceList[1].col == pieceList[2].col)) {
        type = 1;
    }
    std::vector<Piece> neighbor;
    getAllNeighbor(boarder, filed, neighbor);
    size_t i = 0;
    std::vector<Piece> obAns;
    getObliqueNeighbor(boarder, filed, neighbor, obAns);
    for (i = 0; i < neighbor.size(); i++) {
        if (neighbor[i].color != color) {
            break;
        }
    }
    if (i >= neighbor.size()) {
        if (type == 1) {
            if (obAns.size() >= 2 && obAns[0].color == !color && obAns[1].color == !color) {
                return false;
            }
            else {
                return true;
            }
        }
    }
    else {
        return false;
    }

    if (i == 1) {
        return true;
    }

    int cnt = 0;
    for (auto x : obAns) {
        if (x.color == !color) {
            cnt++;
        }
    }
    if (cnt == 3) {
        return false;
    }
    return true;
}

// 中腹3空眼位：横空时斜4个不全白；横折三角4个斜不全白（拐角斜不算）
bool GoBoardWidget::judgeThreeSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
    std::vector<Piece> pieceList;
    for (auto r : filed->pieceFiled) {
        Piece piece;
        piece.row = r.first; piece.col = r.second; piece.color = boarder[r.first][r.second].color;
        pieceList.push_back(piece);
    }
    if (pieceList.size() != 3) {
        qDebug() << "Errorlllllll";
        return false;
    }
    std::vector<Piece> neighbor;
    getAllNeighbor(boarder, filed, neighbor);
    size_t i = 0;
    for (i = 0; i < neighbor.size(); i++) {
        if (neighbor[i].color != color) {
            break;
        }
    }
    if (i < neighbor.size()) {
        return false;
    }
    int type = -1;
    if ((pieceList[0].row == pieceList[1].row && pieceList[1].row == pieceList[2].row)
            || (pieceList[0].col == pieceList[1].col && pieceList[1].col == pieceList[2].col)) {
        type = 1;
    }
    std::vector<Piece> obAns;
    getObliqueNeighbor(boarder, filed, neighbor, obAns);
    for (i = 0; i < neighbor.size(); i++) {
        if (neighbor[i].color != color) {
            break;
        }
    }
    if (type == 1) {
        int cnt = 0;
        for (auto m : obAns) {
            if (m.color == !color) {
                cnt++;
            }
        }
        if (cnt >= 3) {
            return false;
        }
        else {
            return true;
        }
    }
    auto tmp = filed;
    for (auto r = tmp->pieceFiled.begin(); r != tmp->pieceFiled.end(); r++) {
        if (getAceOfOnePoint(boarder, r->first, r->second) == 2) {
            tmp->pieceFiled.erase(r);
            break;
        }
    }
    obAns.clear();
    getObliqueNeighbor(boarder, tmp, neighbor, obAns);
    int cnt = 0;
    for (auto p : obAns) {
        if (p.color == !color) {
            cnt++;
        }
    }
    if (cnt >= 3) {
        return false;
    }
    return true;
}

// 边上4空眼位：正位同色后，丁四/斜四通过坐标和判断；丁四三斜异色则假眼
bool GoBoardWidget::judgeFourSpaceInEdgeIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
    std::vector<Piece> pieceList;
    for (auto r : filed->pieceFiled) {
        Piece piece;
        piece.row = r.first; piece.col = r.second; piece.color = boarder[r.first][r.second].color;
        pieceList.push_back(piece);
    }
    if (pieceList.size() != 4) {
        qDebug() << "Errorlllllll";
        return false;
    }
    std::vector<Piece> neighbor;
    getAllNeighbor(boarder, filed, neighbor);
    size_t i = 0;
    for (i = 0; i < neighbor.size(); i++) {
        if (neighbor[i].color != color) {
            break;
        }
    }
    if (i < neighbor.size()) {
        return false;
    }

    std::set<int> diffRow;
    int diffRowSum = 0;
    std::set<int> diffCol;
    int diffColSum = 0;
    for (auto p : pieceList) {
        diffRow.insert(p.row);
        diffCol.insert(p.col);
        diffRowSum += p.row;
        diffColSum += p.col;
    }
    if ((diffRow.size() == 3 && diffCol.size() == 2) || (diffRow.size() == 2 && diffCol.size() == 3)) {
        if ((diffRow.size() == 3 && diffCol.size() == 2)) {
            if (diffRowSum % 2 != 0) {
                return true;
            }
        }
        if (diffRow.size() == 2 && diffCol.size() == 3) {
            if (diffColSum % 2 != 0) {
                return true;
            }
        }
    }
    else {
        return true;
    }

    std::vector<Piece> obAns;
    getObliqueNeighbor(boarder, filed, neighbor, obAns);
    int cnt = 0;
    for (auto x : obAns) {
        if (x.color == !color) {
            cnt++;
        }
    }
    if (cnt >= 3) {
        return false;
    }
    return true;
}

// 中腹4空眼位：正位同色后，丁四五斜异色则假眼
bool GoBoardWidget::judgeFourSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
    std::vector<Piece> pieceList;
    for (auto r : filed->pieceFiled) {
        Piece piece;
        piece.row = r.first; piece.col = r.second; piece.color = boarder[r.first][r.second].color;
        pieceList.push_back(piece);
    }
    if (pieceList.size() != 4) {
        qDebug() << "Errorlllllll";
        return false;
    }
    std::vector<Piece> neighbor;
    getAllNeighbor(boarder, filed, neighbor);
    size_t i = 0;
    for (i = 0; i < neighbor.size(); i++) {
        if (neighbor[i].color != color) {
            break;
        }
    }
    if (i < neighbor.size()) {
        return false;
    }
    std::set<int> diffRow;
    int diffRowSum = 0;
    std::set<int> diffCol;
    int diffColSum = 0;
    for (auto p : pieceList) {
        diffRow.insert(p.row);
        diffCol.insert(p.col);
        diffRowSum += p.row;
        diffColSum += p.col;
    }
    if ((diffRow.size() == 3 && diffCol.size() == 2) || (diffRow.size() == 2 && diffCol.size() == 3)) {
        if ((diffRow.size() == 3 && diffCol.size() == 2)) {
            if (diffRowSum % 2 != 0) {
                return true;
            }
        }
        if (diffRow.size() == 2 && diffCol.size() == 3) {
            if (diffColSum % 2 != 0) {
                return true;
            }
        }
    }
    else {
        return true;
    }

    std::vector<Piece> obAns;
    getObliqueNeighbor(boarder, filed, neighbor, obAns);
    int cnt = 0;
    for (auto x : obAns) {
        if (x.color == !color) {
            cnt++;
        }
    }
    if (cnt >= 5) {
        return false;
    }
    return true;
}

// BFS计算棋块气数：同色连通扩展，空白邻居计入气（不重复计）
int GoBoardWidget::getAceOfPoint(std::vector<std::vector<Piece>>& boarder, int row, int col, int color) {
    std::queue<std::pair<int, int>> PeaceQue;
    bool book[19][19];
    int ace = 0;
    bool spaceblock[19][19];
    for (int i = 0; i < 19; i++) {
        for (int j = 0 ; j < 19; j++) {
            book[i][j] = 0;
            spaceblock[i][j] = 0;
        }
    }
    PeaceQue.push(std::make_pair(row, col));
    while (!PeaceQue.empty()) {
         std::pair<int,int> p = PeaceQue.front();
         PeaceQue.pop();
         if (p.first > 0) {
             if (boarder[p.first - 1][p.second].color == color && !book[p.first - 1][p.second]) {
                 book[p.first - 1][p.second] = 1;
                 PeaceQue.push(std::make_pair(p.first - 1, p.second));
             }
             if (boarder[p.first - 1][p.second].color == 2 && spaceblock[p.first - 1][p.second] == 0) {
                 spaceblock[p.first - 1][p.second] = 1;
                 ace++;
             }
         }
         if (p.first < BOARDWIDTH - 1) {
             if (boarder[p.first + 1][p.second].color == color && !book[p.first + 1][p.second]) {
                 book[p.first + 1][p.second] = 1;
                 PeaceQue.push(std::make_pair(p.first + 1, p.second));
             }
             if (boarder[p.first + 1][p.second].color == 2 && spaceblock[p.first + 1][p.second] == 0) {
                 spaceblock[p.first + 1][p.second] = 1;
                 ace++;
             }
         }
         if (p.second > 0) {
             if (boarder[p.first][p.second - 1].color == color && !book[p.first][p.second - 1]) {
                 book[p.first][p.second - 1] = 1;
                 PeaceQue.push(std::make_pair(p.first, p.second - 1));
             }
             if (boarder[p.first][p.second - 1].color == 2 && spaceblock[p.first][p.second - 1] == 0) {
                 spaceblock[p.first][p.second - 1] = 1;
                 ace++;
             }
         }
         if (p.second < BOARDWIDTH - 1) {
             if (boarder[p.first][p.second + 1].color == color && !book[p.first][p.second + 1]) {
                 book[p.first][p.second + 1] = 1;
                 PeaceQue.push(std::make_pair(p.first, p.second + 1));
             }
             if (boarder[p.first][p.second + 1].color == 2 && spaceblock[p.first][p.second + 1] == 0) {
                 spaceblock[p.first][p.second + 1] = 1;
                 ace++;
             }
         }
    }
    if (color == 2) {
        if (ace == 0) {
            return 1;
        }
    }
    return ace;
}

// 定式选点：根据盘面匹配定式库，获取后续N步推荐着法（含显示）
void GoBoardWidget::remember(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res) {
    if (DingShiBook == nullptr) {
        qDebug() << "no DingShiBook";
        return;
    }
    if (isOccupied(row, col)) {
        qDebug() << "not black";
        return;
    }
    std::vector<std::vector<Piece>> seqList;
    getEverySeq2(boarder, seqList, color);
    int rotate = 0;
    if (seqList.size() == 0) {
        return;
    }
    {
        auto pieceSeq = seqList[0];
        AdjustPosToLeftDown(pieceSeq, rotate);
        std::cout << std::endl;
        if (rotate == BOTTOMRIGHT) {
            col = 18 - col;
        }
        else if (rotate == TOPLEFT) {
            row = 18 - row;
        }
        else if (rotate == TOPRIGHT) {
            row = 18 - row;
            col = 18 - col;
        }
    }
    for (size_t i = 0; i < seqList.size(); i++) {
        auto pieceSeq = seqList[i];
        AdjustPosToLeftDown(pieceSeq, rotate);
        getNextStep(pieceSeq, DingShiBook, row, col, color, stepN, res);
    }
    {
        adjustColor(seqList);
        std::vector<std::vector<Piece>> colorRes;
        for (size_t i = 0; i < seqList.size(); i++) {
            auto pieceSeq = seqList[i];
            AdjustPosToLeftDown(pieceSeq, rotate);
            getNextStep(pieceSeq, DingShiBook, row, col, !color, stepN, colorRes);
        }
        adjustColor(colorRes);
        for (auto x : colorRes) {
            res.push_back(x);
        }
    }
    adjustResultOrigin(res, rotate);
    showNextNStep2(res);
}

// 同remember，但只获取结果，不进行显示
void GoBoardWidget::remember2(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res) {
    if (DingShiBook == nullptr) {
        qDebug() << "no DingShiBook";
        return;
    }
    if (isOccupied(row, col)) {
        qDebug() << "not black";
        return;
    }
    std::vector<std::vector<Piece>> seqList;
    getEverySeq2(boarder, seqList, color);
    int rotate = 0;
    if (seqList.size() == 0) {
        return;
    }
    {
        auto pieceSeq = seqList[0];
        AdjustPosToLeftDown(pieceSeq, rotate);
        std::cout << std::endl;
        if (rotate == BOTTOMRIGHT) {
            col = 18 - col;
        }
        else if (rotate == TOPLEFT) {
            row = 18 - row;
        }
        else if (rotate == TOPRIGHT) {
            row = 18 - row;
            col = 18 - col;
        }
    }
    for (size_t i = 0; i < seqList.size(); i++) {
        auto pieceSeq = seqList[i];
        AdjustPosToLeftDown(pieceSeq, rotate);
        getNextStep(pieceSeq, DingShiBook, row, col, color, stepN, res);
    }
    {
        adjustColor(seqList);
        std::vector<std::vector<Piece>> colorRes;
        for (size_t i = 0; i < seqList.size(); i++) {
            auto pieceSeq = seqList[i];
            AdjustPosToLeftDown(pieceSeq, rotate);
            getNextStep(pieceSeq, DingShiBook, row, col, !color, stepN, colorRes);
        }
        adjustColor(colorRes);
        for (auto x : colorRes) {
            res.push_back(x);
        }
    }
    adjustResultOrigin(res, rotate);
}

// 按截图做定式选点功能，只要第一步
void GoBoardWidget::remember5(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& res) {
    if (DingShiBook == nullptr) {
        qDebug() << "no DingShiBook";
        return;
    }
    std::vector<std::vector<Piece>> seqList;
    int color = 0;
    if (mTryMode == true) {
        color = mTryColor;
    }
    else {
        color = getCurrentPlayer();
    }
    getEverySeq2(boarder, seqList, color);
    int rotate = 0;
    if (seqList.size() == 0) {
        return;
    }
    for (size_t i = 0; i < seqList.size(); i++) {
        auto pieceSeq = seqList[i];
        AdjustPosToLeftDown(pieceSeq, rotate);
        getNextOneLevelStep(pieceSeq, DingShiBook, res);
    }
    {
        adjustColor(seqList);
        std::vector<std::vector<Piece>> colorRes;
        for (size_t i = 0; i < seqList.size(); i++) {
            auto pieceSeq = seqList[i];
            AdjustPosToLeftDown(pieceSeq, rotate);
            getNextOneLevelStep(pieceSeq, DingShiBook, colorRes);
        }
        adjustColor(colorRes);
        for (auto x : colorRes) {
            res.push_back(x);
        }
    }
    adjustResultOrigin(res, rotate);
}

// 按historyNode序列在定式书中搜索（另一种搜索方式，与图像搜索应让用户选择）
void GoBoardWidget::remember3(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res) {
    Q_UNUSED(boarder)
    if (DingShiBook == nullptr) {
        qDebug() << "no DingShiBook";
        return;
    }
    if (isOccupied(row, col)) {
        qDebug() << "not black";
        return;
    }
    std::vector<std::vector<Piece>> seqList;
    std::vector<Piece> seq;
    auto pNode = historyNode;
    while (pNode != root && pNode != nullptr) {
        seq.push_back(pNode->move);
        pNode = pNode->parent.lock();
    }
    std::reverse(seq.begin(), seq.end());
    std::cout << "seq: ";
    for (auto x : seq) {
        std::cout << showPiece(x).toStdString() + " ";
    }
    std::cout << std::endl;
    std::cout << std::endl;
    seqList.push_back(seq);
    int rotate = 0;
    if (seqList.size() == 0) {
        return;
    }
    {
        auto pieceSeq = seqList[0];
        AdjustPosToLeftDown(pieceSeq, rotate);
        std::cout << std::endl;
        if (rotate == BOTTOMRIGHT) {
            col = 18 - col;
        }
        else if (rotate == TOPLEFT) {
            row = 18 - row;
        }
        else if (rotate == TOPRIGHT) {
            row = 18 - row;
            col = 18 - col;
        }
    }
    for (size_t i = 0; i < seqList.size(); i++) {
        auto pieceSeq = seqList[i];
        AdjustPosToLeftDown(pieceSeq, rotate);
        getNextStep(pieceSeq, DingShiBook, row, col, color, stepN, res);
    }
    {
        adjustColor(seqList);
        std::vector<std::vector<Piece>> colorRes;
        for (size_t i = 0; i < seqList.size(); i++) {
            auto pieceSeq = seqList[i];
            AdjustPosToLeftDown(pieceSeq, rotate);
            getNextStep(pieceSeq, DingShiBook, row, col, !color, stepN, colorRes);
        }
        adjustColor(colorRes);
        for (auto x : colorRes) {
            res.push_back(x);
        }
    }
    adjustResultOrigin(res, rotate);
    showNextNStep2(res);
}

// 按给定序列只获取一层选点
void GoBoardWidget::remember4(std::vector<Piece> seqList, std::vector<std::vector<Piece>>& res) {
    if (DingShiBook == nullptr) {
        qDebug() << "no DingShiBook";
        return;
    }
    std::cout << "seqList: ";
    for (auto x : seqList) {
        std::cout << showPiece(x).toStdString() + " ";
    }
    std::cout << std::endl;
    std::cout << std::endl;
    int rotate = 0;

    auto pieceSeq = seqList;
    AdjustPosToLeftDown(pieceSeq, rotate);
    getNextOneLevelStep(pieceSeq, DingShiBook, res);
    {
        adjustColor(seqList);
        std::vector<std::vector<Piece>> colorRes;

        auto pieceSeq = seqList;
        AdjustPosToLeftDown(pieceSeq, rotate);
        getNextOneLevelStep(pieceSeq, DingShiBook, colorRes);
        adjustColor(colorRes);
        for (auto x : colorRes) {
            res.push_back(x);
        }
    }
    adjustResultOrigin(res, rotate);
}

// 落子合法性检查：模拟落子后判断是否违反禁着（无气且未提子）和打劫规则
bool GoBoardWidget::checkAllowPut(int row, int col, int color, std::vector<std::vector<Piece>>& boarder) {
    if (isOccupied(boarder, row, col)) {
        return false;
    }
    auto newBoard = boarder;
    newBoard[row][col].color = color;
    int eatenNum = 0;
    int safeBook[19][19];
    for (int i = 0; i < 19; i++) {
        for (int j = 0; j < 19; j++) {
            safeBook[i][j] = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        int xx = row + dx[i];
        int yy = col + dy[i];
        if (xx >= 0 && xx < 19 && yy >= 0 && yy < 19
                && newBoard[xx][yy].color == !color) {
            int num = getAceOfPoint(newBoard, xx, yy, newBoard[xx][yy].color);
            if (num == 0) {
                eatenNum += erasePiece(newBoard, xx, yy, safeBook);
            }
        }
    }
    int ace = getAceOfPoint(newBoard, row, col, color);
    if (eatenNum == 1) {
        bool ret = judgeJieZheng(newBoard);
        if (!ret) {
            qDebug() << "can not put because of JieZheng";
            return false;
        }
    }
    if (eatenNum != 0) {
        boarder = newBoard;
    }
    else if (eatenNum == 0 && ace == 0) {
        qDebug() << "禁止放入";
        return false;
    }
    else if (ace < 0) {
        qDebug() << "Fatial Error\n";
        return false;
    }
    return true;
}

// 落子到SGF树节点：检查合法性、创建节点、更新树结构
bool GoBoardWidget::putPiece(Piece piece) {
    int row = piece.row;
    int col = piece.col;
    int color = piece.color;
    if (!isValid(row, col)) {
        return false;
    }
    qDebug() << showPiece(row, col, color);
    if (historyNode != nullptr) {
        for (auto n : historyNode->branches) {
            if (n->move.row == row && n->move.col == col && n->move.color == color) {
                jumptoPiece(n);
                return false;
            }
        }
    }
    if (isOccupied(row, col)) {
        return false;
    }
    if (checkAllowPut(row, col, color, board)) {
        putPiece(row, col, color, board);
        std::shared_ptr<SGFTreeNode> node = std::make_shared<SGFTreeNode>();
        Piece piece;
        piece.row = row; piece.col = col; piece.color = color;
        node->move = piece;
        bool isOtherBranch = false;
        if (historyNode != nullptr) {
            if (historyNode->branches.size() >= 1) {
                isOtherBranch = true;
            }
            historyNode->branches.push_back(node);
            node->parent = historyNode;
        }
        else if (historyNode == nullptr) {
            root->branches.push_back(node);
            node->parent = root;
        }
        setMoveNum(node, isOtherBranch);
        showTreeItem(historyNode);
        swapCurrentPlayer();
        return true;
    }
    return false;
}

// 试下模式左键点击：落子并记录试下序列
void GoBoardWidget::onLeftClickTry(QMouseEvent *event) {
    int margin = 30;
    int gridSize = (width() - 2 * margin) / 19;
    int row = std::round((float)(event->y() - margin) / (float)gridSize);
    int col = std::round((float)(event->x() - margin) / (float)gridSize);
    if (!isValid(row, col)) {
        return;
    }
    int color = currentPlayer == BLACK ? BLACK : WHITE;
    qDebug() << showPiece(row, col, color);

    if (!isValid(row, col)) {
        return;
    }
    if (isOccupied(row, col)) {
        return;
    }
    qDebug() << "putPiece " << showPiece(row, col, mTryColor);
    putPieceTry(row, col, mTryColor);
    if (seqIndex != -1 && seqIndex < (int)mTryModeSeq.size() - 1) {
        mTryModeSeq.erase(mTryModeSeq.begin() + seqIndex + 1, mTryModeSeq.end());
    }
    mTryModeSeq.emplace_back(row, col, mTryColor);
    seqIndex++;
    while (!redoTryStack.empty()) {
        redoTryStack.pop();
    }
    undoTryStack.push(board);
    mTryMode = true;
    swapCurrentPlayer();
    repaint();
}

// 重做：前进到SGF树的第一个分支子节点
void GoBoardWidget::redo() {
    if (mTryMode == true) {
        redoTry();
        return;
    }
    if (root == nullptr) {
        return;
    }
    if (historyNode == nullptr) {
        historyNode = root;
        board = historyNode->boardHistory;
        setCurrentPlayer(BLACK);
        qDebug() << "redo " << historyNode->moveNum << " board " << board.size();
        repaint();
        return;
    }
    if (historyNode->branches.size() == 0) {
        qDebug() << "can not redo";
        repaint();
        return;
    }
    qDebug() << "before redo " << historyNode->moveNum;
    historyNode = historyNode->branches[0];
    board = historyNode->boardHistory;
    swapCurrentPlayer();
    qDebug() << "after redo " << historyNode->moveNum;
    QTreeWidgetItem* item = treeItemMap[historyNode];
    pieceTree->setCurrentItem(item);
    repaint();
}

// 删除SGF树节点：递归删除所有子节点，更新父节点和当前状态
bool GoBoardWidget::deleteSGFNode(std::shared_ptr<SGFTreeNode> node) {
    if (node == nullptr) {
        return false;
    }
    auto parent = node->parent.lock();
    for (auto r = parent->branches.begin(); r != parent->branches.end(); r++) {
        if (*r == node) {
            parent->branches.erase(r);
            for (auto son : node->branches) {
                deleteSGFNode(son);
            }
            node->branches.clear();
            auto *item = treeItemMap[node];
            deleteSGFTreeItemGUI(item, node);
            treeItemMap.erase(node);
            break;
        }
    }
    if (parent == nullptr || parent == root) {
        historyNode = root;
    }
    else {
        historyNode = parent;
    }
    board = historyNode->boardHistory;
    if (historyNode->move.color == 2) {
        setCurrentPlayer(BLACK);
    }
    else {
        setCurrentPlayer(!historyNode->move.color);
    }
    printBoard();
    node->parent.reset();
    node.reset();
    return true;
}

// 双活/死棋判定：有眼杀瞎、单眼对活棋、气差判定
bool GoBoardWidget::isShuanghuoOrDead(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<std::shared_ptr<Filed>>& winResult, std::vector<std::shared_ptr<Filed>>& loseResult, std::vector<std::shared_ptr<Filed>>& balanceResult) {
    Q_UNUSED(balanceResult)
    if (filed->eyeSize == 0) {
        bool flag = true;
        for (auto r : filed->neighborFiled) {
            if (!r->alived && r->eyeSize == 0) {
                flag = false;
            }
        }
        if (flag) {
            loseResult.push_back(filed);
            for (auto r : filed->neighborFiled) {
                winResult.push_back(r);
            }
            return true;
        }
    }
    if (filed->eyeSize == 1) {
        bool flag = true;
        for (auto r : filed->neighborFiled) {
            if (!r->alived) {
                flag = false;
            }
        }
        if (flag) {
            loseResult.push_back(filed);
            return true;
        }
    }

    int x = filed->row;
    int y = filed->col;
    int color = filed->color;
    int ace = getAceOfPoint(boarder, x, y, color);
    bool flag = true;
    for (auto r : filed->neighborFiled) {
        if (getAceOfPoint(boarder, r->row, r->col, r->color) - ace < 2) {
            flag = false;
        }
    }
    if (flag == true) {
        loseResult.push_back(filed);
        for (auto r : filed->neighborFiled) {
            winResult.push_back(r);
        }
    }
    return true;
}

// 获取棋块围起来的区域及其内部空白区域，建立Filed索引
void GoBoardWidget::getFiledAndInner(std::shared_ptr<Filed> filed, std::vector<std::vector<std::shared_ptr<Filed>>> &indexMap) {
    std::vector<std::vector<bool>> visited(HEIGHT, std::vector<bool>(WIDTH, false));
    int territory[3] = {0};
    auto filedLiberties = filed->pieceFiled;
    for (auto piece : filedLiberties) {
        int x = piece.first;
        int y = piece.second;
        std::stack<std::pair<int, int>> stack;
        stack.push({x, y});
        int color = board[x][y].color;
        visited[x][y] = true;
        std::vector<std::vector<bool>> otherVisited(HEIGHT, std::vector<bool>(WIDTH, false));
        while (!stack.empty()) {
            std::pair<int, int> pos = stack.top();
            stack.pop();
            for (int i = 0; i < 4; i++) {
                int newX = pos.first + dx[i], newY = pos.second + dy[i];
                if (isValid(newX, newY)) {
                    if (visited[newX][newY] == true || otherVisited[newX][newY] == true) {
                        continue;
                    }
                    if (board[newX][newY].color == color) {
                        stack.push({newX, newY});
                        visited[newX][newY] = true;
                    } else if (board[newX][newY].color == 2) {
                        territory[2]++;
                        otherVisited[newX][newY] = true;
                        floodFill(newX, newY, visited);
                        std::shared_ptr<Filed> acefiled = std::make_shared<Filed>();
                        acefiled->pieceFiled = filedLiberties;
                        acefiled->row = newX;
                        acefiled->col = newY;
                        acefiled->color = 2;
                        filed->aceFiled.push_back(acefiled);
                        acefiled->roundFiled.push_back(filed);
                        for (auto p : filedLiberties) {
                            indexMap[p.first][p.second] = acefiled;
                        }
                    }
                }
            }
        }
    }
}

// 空白区域连片flood fill：统计周围黑白棋子数量
bool GoBoardWidget::floodFill5(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties) {
    std::stack<std::pair<int, int>> stack;
    stack.push({x, y});
    int color = board[x][y].color;
    if (color != 2) {
        return false;
    }
    visited[x][y] = true;
    bool isBordered = true;
    std::vector<std::vector<bool>> Othervisited(HEIGHT, std::vector<bool>(WIDTH, false));
    while (!stack.empty()) {
        std::pair<int, int> pos = stack.top();
        stack.pop();
        liberties.insert({pos.first, pos.second});
        for (int i = 0; i < 4; i++) {
            int newX = pos.first + dx[i], newY = pos.second + dy[i];
            if (isValid(newX, newY)) {
                if (Othervisited[newX][newY] == true) {
                    continue;
                }
                Othervisited[newX][newY] = true;
                if (board[newX][newY].color == color && visited[newX][newY] == false) {
                    stack.push({newX, newY});
                    visited[newX][newY] = true;
                }
                if (board[newX][newY].color == 0) {
                    territory[0]++;
                } else if (board[newX][newY].color == 1) {
                    territory[1]++;
                } else if (board[newX][newY].color == 2) {
                    territory[2]++;
                }
            }
        }
    }
    return isBordered;
}

// BFS遍历对方棋块，统计被提取的棋子数量
int GoBoardWidget::countCapturedStones2(int color) {
    int captured = 0;
    std::set<std::pair<int, int>> visited;
    for (int i = 0; i < BOARDWIDTH; i++) {
        for (int j = 0; j < BOARDWIDTH; j++) {
            if (board[i][j].color != 2 && board[i][j].color != color && visited.find({i, j}) == visited.end()) {
                if (i == 5 && j == 10) {
                    qDebug() << "point";
                }
                int opponentColor = (color == 1) ? 0 : 1;
                std::set<std::pair<int, int>> group;
                std::set<std::pair<int, int>> liberties;
                std::set<std::pair<int, int>> eyes;
                bool isAlive = bfs(i, j, opponentColor, group, liberties, eyes);
                for (const auto& p : group) {
                    visited.insert(p);
                }
                if (!isAlive) {
                    for (auto r : group) {
                        eatenNowList.push_back(r);
                    }
                    captured += group.size();
                }
            }
        }
    }
    return captured;
}

// 获取棋盘上所有棋子的所有合法排列顺序（用于定式匹配）
void GoBoardWidget::getEverySeq2(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& pieceSeqList, int color) {
    std::vector<Piece> pieceSeq;
    int whiteCnt = 0;
    int blackCnt = 0;
    for (int i = 0; i < BOARDWIDTH; i++) {
        for (int j = 0; j < BOARDWIDTH; j++) {
            if (boarder[i][j].color != 2) {
                pieceSeq.push_back(boarder[i][j]);
                if (boarder[i][j].color == 0) {
                    blackCnt++;
                }
                else if (boarder[i][j].color == 1) {
                    whiteCnt++;
                }
            }
        }
    }
    printBoard2(boarder);
    qDebug() << pieceSeq[0].row << " " << pieceSeq[0].col;
    qDebug() << showPiece(pieceSeq[0]);
    int moreColor = BLACK;
    int n = 0;
    std::set<int> st;
    std::vector<Piece> seq;
    if (blackCnt > whiteCnt + 1) {
        moreColor = 0;
        getSeq2(pieceSeq, n, pieceSeqList, seq, !color, st);
        reverseList(pieceSeqList);
        qDebug() << (moreColor == BLACK ? " black more " : " white more ");
    }
    else if (whiteCnt > blackCnt + 1) {
        moreColor = 1;
        getSeq2(pieceSeq, n, pieceSeqList, seq, !color, st);
        reverseList(pieceSeqList);
        qDebug() << (moreColor == WHITE ? " white more " : " black more ");
    }
    else {
        moreColor = 2;
        color = pieceSeq.size() % 2 == 0? color : !color;
        getSeq(pieceSeq, n, pieceSeqList, seq, color, st);
    }
    for (auto r : pieceSeqList) {
        std::cout << "seq: ";
        for (auto x : r) {
            std::cout << showPiece(x).toStdString() + " ";
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

// 守角定式排列：允许一方先手多下（最多多2子），递归生成所有合法顺序
void GoBoardWidget::getSeq2(std::vector<Piece> pieceSeq, int index, std::vector<std::vector<Piece>>& res, std::vector<Piece> cur, int curColor, std::set<int> st) {
    if (index == (int)pieceSeq.size() && cur.size() == pieceSeq.size()) {
        res.push_back(cur);
        return;
    }
    bool flag = false;
    for (size_t i = 0; i < pieceSeq.size(); i++) {
        if (pieceSeq[i].color == curColor && !st.count(i)) {
            st.insert(i);
            cur.push_back(pieceSeq[i]);
            getSeq2(pieceSeq, index + 1, res, cur, (int)(!curColor), st);
            cur.pop_back();
            st.erase(i);
            flag = true;
        }
    }
    if (!flag && pieceSeq.size() - cur.size() > 0) {
        if (pieceSeq.size() - cur.size() > 2) {
            qDebug() << "Not Allow So Much Same Color First Step";
            res.clear();
            return;
        }
        for (size_t i = 0; i < pieceSeq.size(); i++) {
            if (!st.count(i)) {
                st.insert(i);
                cur.push_back(pieceSeq[i]);
                getSeq2(pieceSeq, index + 1, res, cur, (int)(curColor), st);
                cur.pop_back();
                st.erase(i);
                flag = true;
            }
        }
    }
}

// 在定式书中按序列搜索，找到目标节点后DFS获取后续stepN步分支
void GoBoardWidget::getNextStep(std::vector<Piece> & pieceSeq, std::shared_ptr<SGFTreeNode>& book, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res) {
    size_t i = 0;
    std::shared_ptr<SGFTreeNode> cur = book;
    size_t cnt = 0;
    while (i < pieceSeq.size()) {
        cnt = 0;
        if (cur->branches.size() == 0) {
            return;
        }
        for (auto branch : cur->branches) {
            if (branch->move.row == pieceSeq[i].row
                    && branch->move.col == pieceSeq[i].col
                    && branch->move.color == pieceSeq[i].color) {
                break;
            }
            cnt++;
        }
        if (cnt != cur->branches.size()) {
            cur = cur->branches[cnt];
            i++;
        }
        else {
            break;
        }
    }
    if (i != pieceSeq.size()) {
        return;
    }
    cnt = 0;
    for (auto branch : cur->branches) {
        if (branch->move.row == row
                && branch->move.col == col
                && branch->move.color == color) {
            break;
        }
        cnt++;
    }
    if (cnt == cur->branches.size()) {
        return;
    }
    cur = cur->branches[cnt];
    std::vector<Piece> vec;
    dfs(cur, stepN, res, vec);
    qDebug() << "stepN = " << stepN << " dfs result: " << res.size();
}

// 在定式书中按序列搜索，只获取一层（直接后续）选点
void GoBoardWidget::getNextOneLevelStep(std::vector<Piece> & pieceSeq, std::shared_ptr<SGFTreeNode>& book, std::vector<std::vector<Piece>>& res) {
    size_t i = 0;
    std::shared_ptr<SGFTreeNode> cur = book;
    size_t cnt = 0;
    while (i < pieceSeq.size()) {
        cnt = 0;
        if (cur->branches.size() == 0) {
            return;
        }
        for (auto branch : cur->branches) {
            if (branch->move.row == pieceSeq[i].row
                    && branch->move.col == pieceSeq[i].col
                    && branch->move.color == pieceSeq[i].color) {
                break;
            }
            cnt++;
        }
        if (cnt != cur->branches.size()) {
            cur = cur->branches[cnt];
            i++;
        }
        else {
            break;
        }
    }
    if (i != pieceSeq.size()) {
        return;
    }
    for (auto branch : cur->branches) {
        std::vector<Piece> tmp;
        tmp.push_back(branch->move);
        res.push_back(tmp);
    }
    qDebug() << "has " << res.size() << "dingshi nextPiece";
}

// 将定式序列旋转到左下方位，便于统一存储和匹配
void GoBoardWidget::AdjustPosToLeftDown(std::vector<Piece>& seq, int& rotate) {
    Direction direction = BOTTOMLEFT;
    int dirce[8] = {0};
    for (int i = 0; i < (int)seq.size(); i++) {
        if (seq[i].row <= 9 && seq[i].col <= 9) {
            dirce[TOPLEFT]++;
        }
        if (seq[i].row <= 9 && seq[i].col >= 9) {
            dirce[TOPRIGHT]++;
        }
        if (seq[i].row >= 9 && seq[i].col <= 9) {
            dirce[BOTTOMLEFT]++;
        }
        if (seq[i].row >= 9 && seq[i].col >= 9) {
            dirce[BOTTOMRIGHT]++;
        }
    }
    int maxFreq = 0;
    for (int i = 0; i < 8; i++) {
        if (dirce[i] > maxFreq) {
            direction = Direction(i);
            rotate = Direction(i);
            maxFreq = dirce[i];
        }
    }
    if (direction == BOTTOMLEFT) {
        return;
    }
    for (int i = 0; i < (int)seq.size(); i++) {
        if (direction == BOTTOMRIGHT) {
            seq[i].col = 18 - seq[i].col;
        }
        else if (direction == TOPLEFT) {
            seq[i].row = 18 - seq[i].row;
        }
        else if (direction == TOPRIGHT) {
            seq[i].row = 18 - seq[i].row;
            seq[i].col = 18 - seq[i].col;
        }
    }
}

// 将当前棋局作为定式入库：提取历史序列，旋转到左下后添加（含对称）
bool GoBoardWidget::addDSintoBook() {
    if (DingShiBook == nullptr) {
        qDebug() << "please first read DingShiBook from local";
        return false;
    }
    auto head = DingShiBook;
    auto node = historyNode;
    std::vector<Piece> seq;
    while (node->parent.lock() != nullptr) {
        node = node->parent.lock();
        if (node->branches.size() > 1) {
            qDebug() << "addDS failed: dingshi can not has other branch";
            return false;
        }
    }
    node = node->branches[0];
    while (node != nullptr) {
        seq.push_back(node->move);
        if (!node->branches.empty())
            node = node->branches[0];
        else
            break;
    }
    if (seq.empty()) {
        qDebug() << "has no piece";
        return false;
    }
    int rotate = 0;
    AdjustPosToLeftDown(seq, rotate);
    bool ret1 = addBranchDS(head, seq);
    symmetrization(seq);
    bool ret2 = addBranchDS(head, seq);
    return ret1 && ret2;
}

// 清理形势判断的所有计算结果和Filed索引
void GoBoardWidget::clearCalcResult() {
    filedLiberties.clear();
    for (int i = 0; i < BOARDWIDTH; i++) {
        for (int j = 0; j < BOARDWIDTH; j++) {
            if (indexMap[i][j] != nullptr) {
                auto r = indexMap[i][j];
                r->clear();
            }
        }
    }
    indexMap.clear();
    indexMap.assign(BOARDWIDTH, std::vector<std::shared_ptr<Filed>>(BOARDWIDTH, nullptr));
    for (auto r : whiteFiled) { r->clear(); }
    whiteFiled.clear();
    for (auto r : blackFiled) { r->clear(); }
    blackFiled.clear();
    for (auto r : spaceFiled) { r->clear(); }
    spaceFiled.clear();
    for (auto r : aliveFiled) { r->clear(); }
    aliveFiled.clear();
    for (auto r : fuzzFiled) { r->clear(); }
    fuzzFiled.clear();
    for (auto r : deadFiled) { r->clear(); }
    deadFiled.clear();
    repaint();
}

// 压缩SGF树节点：将单分支序列合并显示，多分支则合并到第一个子节点下
void GoBoardWidget::compress(std::shared_ptr<SGFTreeNode> node) {
    QTreeWidgetItem* item = treeItemMap[node];
    if (node->branches.size() == 1) {
        auto parent = node->parent.lock();
        if (parent == nullptr) {
            qDebug() << "Fatil Error";
            return;
        }
        QTreeWidgetItem* parentItem = item->parent();
        int index = parentItem->indexOfChild(item);
        QList<QTreeWidgetItem*> wlist;
        for (int i = index + 1; i < parentItem->childCount(); i++) {
            wlist.push_back(parentItem->child(i));
        }
        for (int i = 0; i < wlist.size(); i++) {
            parentItem->removeChild(wlist[i]);
            item->addChild(wlist[i]);
        }
    }
    else {
        auto dd = node->branches[0];
        compress(dd);
        auto parent = node->parent.lock();
        if (parent == nullptr) {
            qDebug() << "Fatil Error";
            return;
        }
        QTreeWidgetItem* parentItem = item->parent();
        parentItem->removeChild(treeItemMap[dd]);
        addFrontChild(item, treeItemMap[dd]);
    }
}

// 树压缩：处理2分支节点的GUI合并
void GoBoardWidget::treeCompress(std::shared_ptr<SGFTreeNode> node, QTreeWidgetItem* item) {
    if (node->branches.size() != 2) {
        return;
    }
    if (item == nullptr) {
        QList<QTreeWidgetItem*> wlist;
        QTreeWidgetItem *sonItem = pieceTree->topLevelItem(0);
        for (int i = 1; i < pieceTree->topLevelItemCount(); ++i) {
            wlist.push_back(pieceTree->topLevelItem(i));
        }
        for (int i = 0; i < wlist.size(); i++) {
             pieceTree->takeTopLevelItem(1);
             sonItem->addChild(wlist[i]);
        }
        return;
    }
    if (item->childCount() == 0) {
        auto ppitem = item->parent();
        if (ppitem == nullptr) {
            return;
        }
        if (item != ppitem->child(0)) {
            return;
        }
        auto dage = ppitem->child(1);
        QList<QTreeWidgetItem*> wlist;
        for (int i = 2; i < ppitem->childCount(); i++) {
            wlist.push_back(ppitem->child(i));
        }
        for (int i = 0; i < wlist.size(); i++) {
             ppitem->removeChild(wlist[i]);
             dage->addChild(wlist[i]);
        }
        ppitem->removeChild(dage);
        item->addChild(dage);
    }
    else {
        QList<QTreeWidgetItem*> wlist;
        for (int i = 0; i < item->childCount(); i++) {
            wlist.push_back(item->child(i));
        }
        for (int i = 1; i < wlist.size(); i++) {
            item->removeChild(wlist[i]);
            wlist[0]->addChild(wlist[i]);
        }
    }
}

// BFS删除0气棋块：将同色连通的棋子全部提掉
int GoBoardWidget::erasePiece(std::vector<std::vector<Piece>>& boarder, int row, int col, int (&safeBook)[19][19]) {
    std::queue<std::pair<int, int>> que;
    int color = boarder[row][col].color;
    qDebug() << showPiece(row, col, color);
    que.push(std::make_pair(row, col));
    int eaten = 0;
    while (!que.empty()) {
        std::pair<int,int> p = que.front();
        row = p.first;
        col = p.second;
        que.pop();
        if (safeBook[row][col] == 1) {
            continue;
        }
        qDebug() << showPiece(row, col, color) << " is eaten";
        if (boarder[row][col].color != 2) {
            boarder[row][col].color = 2;
            if (color == 0) { whiteEaten++; }
            else if (color == 1) { blackEaten++; }
            eaten++;
        }
        for (int i = 0; i < 4; i++) {
            int xx = row + dx[i];
            int yy = col + dy[i];
            if (xx >= 0 && xx < 19 && yy >= 0 && yy < 19
                    && boarder[xx][yy].color == color) {
                if (safeBook[xx][yy] == 0) {
                    que.push(std::make_pair(xx, yy));
                }
            }
        }
        safeBook[row][col] = 1;
    }
    return eaten;
}

// 判断棋块是否活棋（基于气集合的简化版本，目前直接返回true）
bool GoBoardWidget::isAlive(std::set<std::pair<int, int>> &liberties) {
    std::set<std::pair<int, int>> visited;
    for (auto p : liberties) {
        int row = p.first;
        int col = p.second;
        for (int i = 0; i < 4; i++) {
            int nx = row + dx[i];
            int ny = col + dy[i];
            if (!isValid(nx, ny) || board[nx][ny].color != 2) {
                continue;
            }
        }
    }
    return true;
}

// BFS识别棋盘上的所有棋块区域，统计每个区域的气数
void GoBoardWidget::identifyRegions() {
    bool visited[19][19];
    for (auto& r : visited) {
        for (auto&b : r) {
            b = false;
        }
    }
    regions.clear();
    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (board[i][j].color != 2 && !visited[i][j]) {
                Region region;
                region.ownerColor = board[i][j].color;
                region.liberties = 0;
                std::queue<std::pair<int, int>> q;
                q.push({i, j});
                visited[i][j] = true;

                while (!q.empty()) {
                    auto r = q.front();
                    int x = r.first;
                    int y = r.second;
                    q.pop();
                    region.points.push_back({x, y});

                    for (int k = 0; k < 4; k++) {
                        int nx = x + dx[k];
                        int ny = y + dy[k];

                        if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
                            if (board[nx][ny].color == region.ownerColor && !visited[nx][ny]) {
                                visited[nx][ny] = true;
                                q.push({nx, ny});
                            } else if (board[nx][ny].color == 2) {
                                region.liberties++;
                            }
                        }
                    }
                }
                regions.push_back(region);
            }
        }
    }
}