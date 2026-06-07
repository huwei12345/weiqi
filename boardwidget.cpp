#include "boardwidget.h"

// GoBoardWidget 核心逻辑：构造函数、模式切换、落子提子、通用工具函数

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
GoBoardWidget::GoBoardWidget(QWidget *parent) : QWidget(parent), hoverRow(-1), hoverCol(-1) {
setMouseTracking(true);
setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
// 加载黑白棋子的图片:/images/black.png
blackPiece = QPixmap(":/images/black.png"); // 使用资源文件
blackPiece = blackPiece.scaled(QSize(30,30), Qt::KeepAspectRatio, Qt::SmoothTransformation);
whitePiece = QPixmap(":/images/white.png"); // 使用资源文件
whitePiece = whitePiece.scaled(QSize(30,30), Qt::KeepAspectRatio, Qt::SmoothTransformation);

mVirBlackPiece = blackPiece;
mVirWhitePiece = whitePiece;
setTransparent(mVirBlackPiece, 180);
setTransparent(mVirWhitePiece, 180);

// 如果你用的是文件路径，可以像这样加载图片
// blackPiece = QPixmap("/path/to/black.png");
// whitePiece = QPixmap("/path/to/white.png");

board.assign(BOARDWIDTH, std::vector<Piece>(BOARDWIDTH));
judgeCalcBoard.assign(BOARDWIDTH, std::vector<int>(BOARDWIDTH, 0));
hasJudgeCalc = false;
zeroBoard = board;
mVirtualBoard = board;
//此处最好不要发信号
currentPlayer = BLACK;
moveNumber = 1;
allNumber = 1;
blackEaten = 0;
whiteEaten = 0;
historyNode = nullptr;
root = std::make_shared<SGFTreeNode>();
root->boardHistory = zeroBoard;
root->parent.reset();
root->move.color = -1;
DingShiBook = nullptr;
mStepN = 20;
mTryMode = false;
seqIndex = -1;
indexMap.assign(HEIGHT, std::vector<std::shared_ptr<Filed>>(WIDTH, nullptr));

for (int i = 0; i < BOARDWIDTH; ++i) {
for (int j = 0; j < BOARDWIDTH; ++j) {
ownership[i][j] = 2;
}
}

mVirtualOpen = false;
mVirtualIndex = -1;
mVirtualMax = -1;
mVirtualRow = -1;
mVirtualCol = -1;
mVirtualColor = -1;

mPutPieceType = BWChange;
mShouShuState = SHOWSHOUSHU;
mMode = PlayMode;
mForbidPut = false;
mJudgeInfo = new JudgeInfo;
mJudgeInfo->reset();
}

GoBoardWidget::~GoBoardWidget() {
    delete mJudgeInfo;
}

void GoBoardWidget::printBoard() {
for (int i = 0; i < HEIGHT; ++i) {
for (int j = 0; j < WIDTH; ++j) {
std::cout << board[i][j].color << " ";
}
std::cout << "\n";
}
}

void GoBoardWidget::setTransparent(QPixmap& pixmap, int level) {
QPixmap temp(pixmap.size());
temp.fill(Qt::transparent);
QPainter p1(&temp);
p1.setCompositionMode(QPainter::CompositionMode_Source);
p1.drawPixmap(0, 0, pixmap);
p1.setCompositionMode(QPainter::CompositionMode_DestinationIn);

//根据QColor中第四个参数设置透明度，此处position的取值范围是0～255
p1.fillRect(temp.rect(), QColor(0, 0, 0, level));
p1.end();
pixmap = temp;
}

void GoBoardWidget::setBAlways() {
mPutPieceType = BAlways;
swapCurrentPlayer();
}

void GoBoardWidget::setWAlways() {
mPutPieceType = WAlways;
swapCurrentPlayer();
}

bool GoBoardWidget::inCorner(int x, int y) {
if ((x == 0 || x == 18) && (y == 0 || y == 18)) {
return true;
}
return false;
}

bool GoBoardWidget::inEdge(int x, int y) {
if (x == 0 || y == 0 || x == 18 || y == 18) {
return true;
}
return false;
}

bool GoBoardWidget::inCenter(int x, int y) {
if (x > 0 && x < 18 && y > 0 && y < 18) {
return true;
}
return false;
}

bool GoBoardWidget::putPiece(std::shared_ptr<SGFTreeNode>& node, int OtherBranchPut, std::vector<std::vector<Piece>>& boarder) {
int row = node->move.row;
int col = node->move.col;
int color = node->move.color;
if (checkAllowPut(row, col, color, boarder)) {
putPiece(row, col, color, boarder);
showPoint(row, col, color);
setMoveNum(node, OtherBranchPut);
swapCurrentPlayer();
return true;
}
else {
qDebug() << "not allow put ";
return false;
}
}

void GoBoardWidget::putPiece(int row, int col, int color, std::vector<std::vector<Piece>>& boarder) {
boarder[row][col].color = color;
boarder[row][col].row = row;
boarder[row][col].col = col;
}

bool GoBoardWidget::putPieceTry(int row, int col, int color) {
if (checkAllowPut(row, col, color, board)) {
putPiece(row, col, color, board);
showPoint(row, col, color);
return true;
}
else {
qDebug() << "not allow put ";
return false;
}
}

void GoBoardWidget::delPiece(int row, int col) {
board[row][col].color = 2;
board[row][col].row = row;
board[row][col].col = col;
}

void GoBoardWidget::setMoveNum(std::shared_ptr<SGFTreeNode>& node, int OtherBranchPut) {
auto p = node->parent.lock();
if (p == nullptr || OtherBranchPut) {
node->moveNum = 1;
}
else {
node->moveNum = p->moveNum + 1;
}
if (!OtherBranchPut) {
//不计入总分支长度与undo redo逻辑
if (allNumber < node->moveNum) {
allNumber = node->moveNum;
}
//TOSEE:这里需要改吗？上一个节点 historyNode目前对应所有结点，也可以只对应主线结点。
}
node->move.moveNumber = node->moveNum;
board[node->move.row][node->move.col].moveNumber = node->moveNum;  // 记录下棋的手数
node->boardHistory = board;

historyNode = node;
}

QTreeWidgetItem* GoBoardWidget::makeTreeItem(std::shared_ptr<SGFTreeNode> node) {
if (node == nullptr || node == root) {
return nullptr;
}
QTreeWidgetItem* item = new QTreeWidgetItem;
auto piece = node->move;
QString str = colToChar(piece.col) + QString::number(19 - piece.row) + " " + (piece.color == 0 ? "B" : "W");
QString str2 = QString::number(node->moveNum) + "  ";
//QString::number(node->move.moveNumber) + " is " + (isBranch ? "yes" : "no")
item->setText(0, str);
item->setText(1, str2);
treeItemMap[node] = item;
TreeData data;
data.node = node;
data.index = node->moveNum;
QVariant variant = QVariant::fromValue(data);
item->setData(0, 1, variant);
return item;
}

bool GoBoardWidget::isNodeDizi(std::shared_ptr<SGFTreeNode> node) {
if (node == nullptr || node == root) {
return true;
}
auto pa = node->parent.lock();
if (pa == nullptr) {
qDebug() << "Dizi Error";
return true;
}
return pa->branches.size() == 1;
}

void GoBoardWidget::addFrontChild(QTreeWidgetItem* parent, QTreeWidgetItem* son) {
QList<QTreeWidgetItem*> wlist;
for (int i = 0; i < parent->childCount(); i++) {
wlist.push_back(parent->child(i));
}
for (int i = 0; i < wlist.size(); i++) {
parent->removeChild(wlist[i]);
}
parent->addChild(son);
for (int i = 0; i < wlist.size(); i++) {
parent->addChild(wlist[i]);
}
}

void GoBoardWidget::putAIPiece(Piece* piece) {
if (piece) {
putPiece(*piece);
delete piece;
repaint();
}
}

void GoBoardWidget::jumptoPiece(std::shared_ptr<SGFTreeNode> node) {
    if (node == nullptr || node == historyNode) {
        return;
    }
    historyNode = node;
    board = historyNode->boardHistory;
    // 记录该节点在父分支中的 index
    auto p = historyNode->parent.lock();
    if (p) {
        for (size_t i = 0; i < p->branches.size(); i++) {
            if (p->branches[i] == historyNode) {
                mActiveBranchIndex = i;
                break;
            }
        }
    }
    setCurrentPlayer(historyNode->move.color == BLACK ? WHITE : BLACK);
    QTreeWidgetItem* item = treeItemMap[historyNode];
    pieceTree->setCurrentItem(item);
    repaint();
    emit moveChanged(historyNode->moveNum);
}

std::shared_ptr<SGFTreeNode> GoBoardWidget::jumptoPiece(int index) {
if (index == 0) {
jumptoPiece(root);
return root;
}
if (index <= 0 || index > allNumber) {
qDebug() << "error index " << index;
}
if (root == nullptr || root->branches.size() == 0) {
return nullptr;
}
auto node = root->branches[0];
while (index != 1) {
if (node->branches.size() > 0) {
node = node->branches[0];
}
else {
qDebug() << "can not jump to " << index;
}
index--;
}
jumptoPiece(node);
return node;
}

void GoBoardWidget::passOnePiece() {
qDebug() << (currentPlayer == BLACK ? "BLACK " : "WHITE ") << "pass One Piece";
swapCurrentPlayer();
repaint();
}

void GoBoardWidget::undo() {
    if (mTryMode) {
        undoTry();
        return;
    }
    if (historyNode == nullptr) {
        return;
    }
    auto p = historyNode->parent.lock();
    if (p == nullptr) {
        historyNode = nullptr;
        board = zeroBoard;
        setCurrentPlayer(BLACK);
        repaint();
        emit moveChanged(0);
        return;
    }
    historyNode = p;
    board = historyNode->boardHistory;
    mActiveBranchIndex = 0;
    setCurrentPlayer(historyNode->move.color == BLACK ? WHITE : BLACK);
    QTreeWidgetItem* item = treeItemMap[historyNode];
    pieceTree->setCurrentItem(item);
    repaint();
    emit moveChanged(historyNode->moveNum);
}

void GoBoardWidget::undoTry() {
    if (undoTryStack.empty()) {
        return;
    }
    auto b = undoTryStack.top();
    undoTryStack.pop();
    redoTryStack.push(b);
    if (undoTryStack.empty()) {
        if (historyNode != nullptr) {
            board = historyNode->boardHistory;
        } else {
            board = zeroBoard;
        }
    } else {
        board = undoTryStack.top();
    }
    seqIndex--;
    repaint();
}

void GoBoardWidget::redoTry() {
    if (redoTryStack.empty()) {
        return;
    }
    auto b = redoTryStack.top();
    redoTryStack.pop();
    undoTryStack.push(b);
    if (undoTryStack.empty()) {
        if (historyNode != nullptr) {
            board = historyNode->boardHistory;
        } else {
            board = zeroBoard;
        }
    } else {
        board = undoTryStack.top();
    }
    seqIndex++;
    repaint();
}

void GoBoardWidget::selectPreviousItem() {
QTreeWidgetItem *currentItem = pieceTree->currentItem();
if (currentItem) {
QTreeWidgetItem *prevItem = pieceTree->itemAbove(currentItem);
if (prevItem) {
pieceTree->setCurrentItem(prevItem);
}
}
}

void GoBoardWidget::selectNextItem() {
QTreeWidgetItem *currentItem = pieceTree->currentItem();
if (currentItem) {
QTreeWidgetItem *nextItem = pieceTree->itemBelow(currentItem);
if (nextItem) {
pieceTree->setCurrentItem(nextItem);
}
}
}

void GoBoardWidget::showAnalyzeResult(const AnalyzeInfo& info) {
qDebug() << "showAnalyzeResult";
mCurrentAnalyze = info;
repaint();
}

void GoBoardWidget::stopAnalyze() {
mCurrentAnalyze.infoMoveList.clear();
repaint();
}

void GoBoardWidget::clear() {
board = zeroBoard;
moveNumber = 0;
allNumber = 0;
blackEaten = 0;
whiteEaten = 0;
setCurrentPlayer(BLACK);
repaint();
clearJudge();
clearRoot();
treeItemMap.clear();
pieceTree->clear();
}

void GoBoardWidget::openAIMode(bool open) {
mMode = open ? AIMode : PlayMode;
if (mMode == AIMode) {
qDebug() << "AIMode open";
}
else {
qDebug() << "new Mode" <<  mMode;
}
}

void GoBoardWidget::openTryMode(bool open) {
mTryMode = open;
if (mTryMode == false) {
setBWChange();
mTryModeSeq.clear();
seqIndex = -1;
while (!undoTryStack.empty()) {
undoTryStack.pop();
}
while (!redoTryStack.empty()) {
redoTryStack.pop();
}
refresh();
}
else {
mTryColor = currentPlayer;
repaint();
setBWChange();
}
}

void GoBoardWidget::refresh() {
if (historyNode == nullptr) {
board = zeroBoard;
repaint();
return;
}
board = historyNode->boardHistory;
repaint();
}

void GoBoardWidget::startChooseMode() {
moldMode = mMode;
mMode = ChooseMode;
}

void GoBoardWidget::setCurrentPlayer(int color) {
currentPlayer = color;
emit playerChange(currentPlayer);
}

void GoBoardWidget::swapCurrentPlayer() {
if (mTryMode) {
if (mPutPieceType == BWChange) {
mTryColor = mTryColor == BLACK ? WHITE : BLACK;
}
else if (mPutPieceType == BAlways) {
mTryColor = BLACK;

}
else if (mPutPieceType == WAlways) {
mTryColor = WHITE;
}
}
else {
if (mPutPieceType == BWChange) {
currentPlayer = currentPlayer == BLACK ? WHITE : BLACK;
}
else if (mPutPieceType == BAlways) {
currentPlayer = BLACK;
}
else if (mPutPieceType == WAlways) {
currentPlayer = WHITE;
}
}
//同时设置界面label提示，或者通知mainWindow? emit playerChange(currentPlayer);
//setColorLabel(currentPlayer);
emit playerChange(currentPlayer);
}

void GoBoardWidget::ChangeShouShuState() {
if (mShouShuState == SHOWSHOUSHU) {
mShouShuState = NOSHOWSHU;
}
else {
mShouShuState = SHOWSHOUSHU;
}
repaint();
}

bool GoBoardWidget::isOccupied(int row, int col) {
// 检查是否有棋子在这个位置
if (board[row][col].color != 2) {
return true;
}
return false;
}

bool GoBoardWidget::isOccupied(std::vector<std::vector<Piece>> &boarder, int row, int col) {
// 检查是否有棋子在这个位置
if (boarder[row][col].color != 2) {
return true;
}
return false;
}

void GoBoardWidget::closeVirtualStep() {
mVirtualOpen = false;
mVirtualMax = -1;
mVirtualIndex = -1;
mVirtualBoard = zeroBoard;
mVirtualAns.clear();
}


