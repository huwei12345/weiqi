#include "boardwidget.h"

// 绘制与交互：paintEvent、鼠标/键盘事件、棋盘绘制、AI 分析显示

void GoBoardWidget::paintAIAnalyze(QPainter& painter, int gridSize, int mx, int my) {
QPen penold = painter.pen();
int row = 0;
int col = 0;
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
painter.drawEllipse(mx + j * gridSize - whitePiece.width() / 2,
my + i * gridSize - whitePiece.width() / 2, whitePiece.width(), whitePiece.width());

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
row = my + i * gridSize - 4;
col = mx + j * gridSize - 13;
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
painter.drawPixmap(mx + p.col * gridSize - whitePiece.width() / 2,
my + p.row * gridSize - whitePiece.height() / 2,
mVirWhitePiece);
}
else if (color == 0) {
painter.drawPixmap(mx + p.col * gridSize - blackPiece.width() / 2,
my + p.row * gridSize - blackPiece.height() / 2,
mVirBlackPiece);
}
int row = my + p.row * gridSize + 5;
int col = 0;
QString text = QString::number(cnt);
if (cnt < 10) {
col = mx + p.col * gridSize - 5;
}
else if (cnt >= 10 && cnt < 100) {
col = mx + p.col * gridSize - 10;
}
else if (cnt >= 100) {
col = mx + p.col * gridSize - 15;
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

void GoBoardWidget::updateVirtualMoveLabel(QPainter& painter, int gridSize, int mx, int my, std::vector<std::vector<Piece>>& virtualBoard) {
QPen penold = painter.pen();
QString text;
for (int i = 0; i < BOARDWIDTH; i++) {
for (int j = 0; j < BOARDWIDTH; j++) {
if (virtualBoard[i][j].color == 2) {
continue;
}
int row = my + i * gridSize + 5;
int col = 0;
text = QString::number(virtualBoard[i][j].moveNumber);
if (virtualBoard[i][j].moveNumber < 10) {
col = mx + j * gridSize - 5;
}
else if (virtualBoard[i][j].moveNumber >= 10 && virtualBoard[i][j].moveNumber < 100) {
col = mx + j * gridSize - 10;
}
else if (virtualBoard[i][j].moveNumber >= 100) {
col = mx + j * gridSize - 15;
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

void GoBoardWidget::updateMoveLabel(QPainter& painter, int gridSize, int mx, int my) {
if (historyNode == nullptr) {
return;
}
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
int row = my + piece.row * gridSize + 5;
int col = 0;
text = QString::number(p->moveNum);
if (p->moveNum < 10) {
col = mx + piece.col * gridSize - 5;
}
else if (p->moveNum >= 10 && p->moveNum < 100) {
col = mx + piece.col * gridSize - 10;
}
else if (p->moveNum >= 100) {
col = mx + piece.col * gridSize - 15;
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

void GoBoardWidget::updateTrySeq(QPainter& painter, int gridSize, int mx, int my) {
QPen penold = painter.pen();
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
int row = my + piece.row * gridSize + 5;
int col = 0;
text = QString::number(moveNum);
if (moveNum < 10) {
col = mx + piece.col * gridSize - 5;
}
else if (moveNum >= 10 && moveNum < 100) {
col = mx + piece.col * gridSize - 10;
}
else if (moveNum >= 100) {
col = mx + piece.col * gridSize - 15;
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
// 以较小边为基准计算棋盘，保证正方形完整显示
int minSide = qMin(width(), height());
int margin = 40;
int gridSize = (minSide - 2 * margin) / (boardSize - 1);
int boardPixel = gridSize * (boardSize - 1);
// 居中偏移
int offsetX = (width() - boardPixel) / 2;
int offsetY = (height() - boardPixel) / 2;
int mx = offsetX;
int my = offsetY;

// 绘制背景
painter.fillRect(0, 0, width(), height(), QColor(43, 43, 43));
// 棋盘木纹边框
painter.fillRect(mx - 8, my - 8, boardPixel + 16, boardPixel + 16, QColor(210, 175, 120));
painter.fillRect(mx - 4, my - 4, boardPixel + 8, boardPixel + 8, QColor(222, 188, 135));

// 绘制棋盘线条
QPen pen;
pen.setColor(QColor(60, 40, 20));
pen.setWidth(1);
painter.setPen(pen);
for (int i = 0; i < boardSize; ++i) {
painter.drawLine(mx + gridSize * i, my, mx + gridSize * i, my + boardPixel);
painter.drawLine(mx, my + gridSize * i, mx + boardPixel, my + gridSize * i);
}
// 边框加粗
QPen borderPen(QColor(60, 40, 20), 2);
painter.setPen(borderPen);
painter.drawRect(mx, my, boardPixel, boardPixel);

// 绘制星位
QBrush starBrush(QColor(60, 40, 20));
painter.setBrush(starBrush);
painter.setPen(Qt::NoPen);
int starPoints[][2] = {{3,3},{3,9},{3,15},{9,3},{9,9},{9,15},{15,3},{15,9},{15,15}};
for (auto& sp : starPoints) {
painter.drawEllipse(QPoint(mx + sp[1] * gridSize, my + sp[0] * gridSize), 3, 3);
}

// 标注坐标
QFont font = painter.font();
font.setPointSize(9);
font.setBold(false);
painter.setFont(font);
QPen coordPen(QColor(120, 90, 50));
painter.setPen(coordPen);
for (int i = 0; i < boardSize; ++i) {
painter.drawText(mx + gridSize * i - 4, my - 14, colToChar(i));
painter.drawText(mx - 28, my + gridSize * i + 4, QString::number(boardSize - i));
}

// 绘制AI分析
paintAIAnalyze(painter, gridSize, mx, my);

// 绘制棋子
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
if (board[i][j].color == 1) {
painter.drawPixmap(mx + j * gridSize - whitePiece.width() / 2,
my + i * gridSize - whitePiece.height() / 2, whitePiece);
}
else if (board[i][j].color == 0) {
painter.drawPixmap(mx + j * gridSize - blackPiece.width() / 2,
my + i * gridSize - blackPiece.height() / 2, blackPiece);
}
}
}

// 更新手数显示
if (mShouShuState == SHOWSHOUSHU) {
if (mTryMode == false) updateMoveLabel(painter, gridSize, mx, my);
else updateTrySeq(painter, gridSize, mx, my);
}

for (auto p : filedLiberties) {
painter.setBrush(QBrush(Qt::green));
painter.drawRect(mx + p.second * gridSize - 6, my + p.first * gridSize - 6, 12, 12);
}

// 领地归属标记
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
painter.drawRect(mx + p.second * gridSize - 6, my + p.first * gridSize - 6, 12, 12);
} else if (liber->belong == 1) {
painter.setBrush(QBrush(Qt::white));
painter.drawRect(mx + p.second * gridSize - 6, my + p.first * gridSize - 6, 12, 12);
} else {
painter.setBrush(QBrush(Qt::black));
QPoint points1[3] = {
QPoint(mx + p.second * gridSize - 6, my + p.first * gridSize - 6),
QPoint(mx + p.second * gridSize - 6, my + p.first * gridSize + 6),
QPoint(mx + p.second * gridSize + 6, my + p.first * gridSize + 6)
};
painter.drawPolygon(points1, 3);
painter.setBrush(QBrush(Qt::white));
QPoint points2[3] = {
QPoint(mx + p.second * gridSize + 6, my + p.first * gridSize + 6),
QPoint(mx + p.second * gridSize - 6, my + p.first * gridSize - 6),
QPoint(mx + p.second * gridSize + 6, my + p.first * gridSize - 6)
};
painter.drawPolygon(points2, 3);
}
}
}
}
}
}

// AI ownership
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
if (ownership[i][j] == 0) {
painter.setBrush(QBrush(Qt::yellow));
painter.drawRect(mx + j * gridSize - 6, my + i * gridSize - 6, 12, 12);
} else if (ownership[i][j] == 1) {
painter.setBrush(QBrush(Qt::gray));
painter.drawRect(mx + j * gridSize - 6, my + i * gridSize - 6, 12, 12);
}
}
}

// 虚子显示
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
if (mVirtualBoard[i][j].color == 1) {
painter.drawPixmap(mx + j * gridSize - whitePiece.width() / 2,
my + i * gridSize - whitePiece.height() / 2, mVirWhitePiece);
} else if (mVirtualBoard[i][j].color == 0) {
painter.drawPixmap(mx + j * gridSize - blackPiece.width() / 2,
my + i * gridSize - blackPiece.height() / 2, mVirBlackPiece);
}
}
}
updateVirtualMoveLabel(painter, gridSize, mx, my, mVirtualBoard);

// 终局判定
if (hasJudgeCalc) {
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
if (judgeCalcBoard[i][j] == 0) {
painter.setBrush(QBrush(Qt::black));
painter.drawRect(mx + j * gridSize - 6, my + i * gridSize - 6, 12, 12);
} else if (judgeCalcBoard[i][j] == 1) {
painter.setBrush(QBrush(Qt::white));
painter.drawRect(mx + j * gridSize - 6, my + i * gridSize - 6, 12, 12);
}
}
}
}

// 鼠标悬浮预览
if (!mTryMode) {
if (hoverRow != -1 && hoverCol != -1 && isValid(hoverRow, hoverCol)) {
if (currentPlayer == BLACK) {
painter.setBrush(QBrush(Qt::black));
painter.drawRect(mx + hoverCol * gridSize - 5, my + hoverRow * gridSize - 5, 10, 10);
}
else {
painter.setBrush(QBrush(Qt::white));
painter.drawRect(mx + hoverCol * gridSize - 5, my + hoverRow * gridSize - 5, 10, 10);
}
}
}
else {
if (hoverRow != -1 && hoverCol != -1 && isValid(hoverRow, hoverCol)) {
if (mTryColor == 0) {
painter.setBrush(QBrush(Qt::black));
painter.drawRect(mx + hoverCol * gridSize - 5, my + hoverRow * gridSize - 5, 10, 10);
}
else {
painter.setBrush(QBrush(Qt::white));
painter.drawRect(mx + hoverCol * gridSize - 5, my + hoverRow * gridSize - 5, 10, 10);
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
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
if (isOccupied(row, col)) {
qDebug() << "not black";
return;
}
qDebug() << showPiece(row, col, 2) << " is BEye ? " << isEye(row, col, 0);
qDebug() << showPiece(row, col, 2) << " is WEye ? " << isEye(row, col, 1);
} else if (event->key() == Qt::Key_R && event->modifiers() == Qt::ControlModifier) {
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
std::vector<std::vector<Piece>> ans;
searchJosekiByBoard(board, row, col, currentPlayer, mStepN, ans);
} else if (event->key() == Qt::Key_T && event->modifiers() == Qt::ControlModifier) {
passOnePiece();
} else if ((event->key() == Qt::Key_B || event->key() == Qt::Key_W) && event->modifiers() == Qt::ControlModifier) {
if (!mTryMode) {
qDebug() << "please open TryMode";
return;
}
bool isBlack = (event->key() == Qt::Key_B);
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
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
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
closeVirtualStep();
searchJosekiByBoardQuiet(board, row, col, currentPlayer, mStepN, mVirtualAns);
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
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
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
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
if (board[row][col].color != 2) {
qDebug() << canbeZhengzi(board, row, col);
}
} else if (event->key() == Qt::Key_M && event->modifiers() == Qt::ControlModifier) {
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
QPoint mousePos = this->mapFromGlobal(QCursor::pos());
int row = std::round((float)(mousePos.y() - my) / (float)gridSize);
int col = std::round((float)(mousePos.x() - mx) / (float)gridSize);
std::vector<std::vector<Piece>> ans;
searchJosekiByHistory(board, row, col, currentPlayer, mStepN, ans);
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
} else if (event->key() == Qt::Key_Left && event->modifiers() == Qt::NoModifier) {
undo();
} else if (event->key() == Qt::Key_Right && event->modifiers() == Qt::NoModifier) {
redo();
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

void GoBoardWidget::onLeftClickTry(QMouseEvent *event) {
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
int row = std::round((float)(event->y() - my) / (float)gridSize);
int col = std::round((float)(event->x() - mx) / (float)gridSize);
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

bool GoBoardWidget::onLeftClick(QMouseEvent *event) {
if (mTryMode == true) {
onLeftClickTry(event);
return false;
}
if (mForbidPut == true) {
qDebug() << "wait Opponent";
return false;
}
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
Piece piece;
piece.row = std::round((float)(event->y() - my) / (float)gridSize);
piece.col = std::round((float)(event->x() - mx) / (float)gridSize);
piece.color = currentPlayer == BLACK ? BLACK : WHITE;
if (mMode == ChooseMode) {
if (isValid(piece.row, piece.col) && isOccupied(board, piece.row, piece.col)) {
piece = board[piece.row][piece.col];
emit ChoosePieceNow(piece);
}
return false;
}
bool ret = putPiece(piece);
// 触发重绘
if (ret) {
emit putOnePiece(piece);
}
repaint();
return ret;
}

void GoBoardWidget::onRightClick(QMouseEvent *event) {
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;
int row = std::round((float)(event->y() - my) / (float)gridSize);
int col = std::round((float)(event->x() - mx) / (float)gridSize);
if (!isValid(row, col)) {
return;
}
// 输出点击的棋盘坐标
// 检查该位置是否已经有棋子
if (isOccupied(row, col)) {
qDebug() << showPiece(row, col, board[row][col].color) << " Ace: " << getAceOfPoint(board, row, col, board[row][col].color);
}
else {
qDebug() << "block  row " << row << " col "<<  col;
qDebug() << showPiece(row, col, board[row][col].color) << getAceOfPoint(board, row, col, board[row][col].color);
}
}

void GoBoardWidget::mousePressEvent(QMouseEvent *event) {
if (event->button() == Qt::RightButton) {
onRightClick(event);
} else if (event->button() == Qt::LeftButton) {
if (mMode == AIMode) {
bool ret = onLeftClick(event);
if (ret) {
if (historyNode == nullptr) {
return;
}
qDebug() << "human play : " << showPiece(historyNode->move);
waitAIPutPiece();
}
}
else {
onLeftClick(event);
}
}
}

void GoBoardWidget::waitAIPutPiece() {
waitAIFlag = true;
emit getAIPiece(historyNode->move, getCurrentPlayer());
}

void GoBoardWidget::mouseMoveEvent(QMouseEvent *event) {
int margin = 40;
int minSide = qMin(width(), height());
int gridSize = (minSide - 2 * margin) / 18;
int mx = (width() - gridSize * 18) / 2;
int my = (height() - gridSize * 18) / 2;

int row = std::round((float)(event->y() - my) / (float)gridSize);
int col = std::round((float)(event->x() - mx) / (float)gridSize);
// 如果鼠标位置发生变化，更新坐标并触发重绘
if (row != hoverRow || col != hoverCol) {
hoverRow = row;
hoverCol = col;

// 触发窗口重绘
update();
}
}

void GoBoardWidget::wheelEvent(QWheelEvent *event) {
// 获取滚轮的偏移量
int delta = event->angleDelta().y();  // 获取滚动的距离，正值表示上滚，负值表示下滚

if (delta > 0) {
// 向上滚动，执行撤销操作
undo();
} else if (delta < 0) {
// 向下滚动，执行重做操作
redo();
}
}

