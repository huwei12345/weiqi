#include "boardwidget.h"

// SGF 操作：棋谱读写、树节点管理、TreeWidget 显示、压缩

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

void GoBoardWidget::redo() {
    if (mTryMode) {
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
        repaint();
        emit moveChanged(0);
        return;
    }
    if (historyNode->branches.empty()) {
        return;
    }
    // 选择分支：优先用 mActiveBranchIndex，超出范围时回退到 0
    int idx = mActiveBranchIndex;
    if (idx >= (int)historyNode->branches.size()) {
        idx = 0;
    }
    historyNode = historyNode->branches[idx];
    mActiveBranchIndex = 0;
    board = historyNode->boardHistory;
    setCurrentPlayer(historyNode->move.color == BLACK ? WHITE : BLACK);
    QTreeWidgetItem* item = treeItemMap[historyNode];
    pieceTree->setCurrentItem(item);
    repaint();
    emit moveChanged(historyNode->moveNum);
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
QString GoBoardWidget::colToChar(int col) {
QString numx;
if (col >= 8) {
numx = QString('A' + col + 1);
}
else {
numx = QString('A' + col);
}
return numx;
}

void GoBoardWidget::clearRoot() {
historyNode = nullptr;
treeItemMap.clear();
board = zeroBoard;
clearBranch(root);
root = nullptr;
root = std::make_shared<SGFTreeNode>();
root->boardHistory = zeroBoard;
root->parent.reset();
root->move.color = -1;
}

void GoBoardWidget::clearBranch(std::shared_ptr<SGFTreeNode>& node) {
for (auto p : node->branches) {
clearBranch(p);
}
node->parent.reset();
node->branches.clear();
}

bool GoBoardWidget::readSGF(const std::string &filename) {
if (root != nullptr) {
//清除原棋盘和SFG
clear();
}
root = sgfParser.parse(filename, setupInfo);
if (root == nullptr) {
return false;
}
root->move.color = -1;
showSGF(root, nullptr, 0, 0);
repaint();
parsesetupInfo(setupInfo, mSetting);
return true;
}

void GoBoardWidget::parsesetupInfo(std::map<std::string, std::string> &setupInfo, GameSettings& mSetting) {
if (setupInfo.count("Komi")) {
double komi = std::stof(setupInfo["Komi"]);
if (komi >= 0 && komi <= 100) {
mSetting.komi = komi;
}
qDebug() << "Read KM " << mSetting.komi;
}
}

bool GoBoardWidget::saveSGF(const std::string &filename) {
return sgfParser.saveSGF(filename, root, setupInfo);
}

bool GoBoardWidget::deleteSGFTreeItem(QTreeWidgetItem* item) {
if (item == nullptr) {
return false;
}
TreeData data = item->data(0, 1).value<TreeData>();
auto node = data.node.lock();
deleteSGFNode(node);
repaint();
return true;
}

bool GoBoardWidget::deleteSGFTreeItemGUI(QTreeWidgetItem* item, std::shared_ptr<SGFTreeNode> node) {
Q_UNUSED(node)
if (item == nullptr) {
return false;
}
auto p = item->parent();
if (p == nullptr) {
int index = pieceTree->indexOfTopLevelItem(item);
pieceTree->takeTopLevelItem(index);
}
else {
p->removeChild(item);
}
return true;
}

void GoBoardWidget::printBoard2(std::vector<std::vector<Piece>> & boarder) {
for (int i = 0; i < HEIGHT; ++i) {
for (int j = 0; j < WIDTH; ++j) {
if (boarder[i][j].color == 0) {
std::cout << "B ";
} else if (boarder[i][j].color == 1) {
std::cout << "W ";
} else {
std::cout << ". ";  // 空格
}
}
std::cout << std::endl;
}
std::cout << std::endl;
}

