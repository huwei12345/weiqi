#include "boardwidget.h"

// 定式系统：定式匹配、选点显示、入库、旋转对称变换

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
bool GoBoardWidget::loadDingShiBook(const std::string &filename) {
mDingShiBookPath = filename;
DingShiBook = sgfParser.parse(filename, DingShiSetupInfo);
return true;
}

bool GoBoardWidget::storeDingShiBook(std::string &filename) {
if (filename == "") {
filename = mDingShiBookPath;
}
return sgfParser.saveSGF(filename, DingShiBook, DingShiSetupInfo);
}

void GoBoardWidget::getSeq(std::vector<Piece> pieceSeq, int index, std::vector<std::vector<Piece>>& res, std::vector<Piece> cur, int curColor, std::set<int> st) {
if (index == (int)pieceSeq.size() && cur.size() == pieceSeq.size()) {
res.push_back(cur);
return;
}
for (size_t i = 0; i < pieceSeq.size(); i++) {
if (pieceSeq[i].color == curColor && !st.count(i)) {
st.insert(i);
cur.push_back(pieceSeq[i]);
getSeq(pieceSeq, index + 1, res, cur, (int)(!curColor), st);
cur.pop_back();
st.erase(i);
}
}
}

void GoBoardWidget::reverseList(std::vector<std::vector<Piece>>& pieceSeqList) {
for (auto &seq : pieceSeqList) {
std::reverse(seq.begin(), seq.end());
}
}

void GoBoardWidget::showXuanDian() {
if (historyNode == root || historyNode == nullptr) {
return;
}
closeVirtualStep();
std::vector<Piece> seqList;
auto pNode = historyNode;
while (pNode != root && pNode != nullptr) {
seqList.push_back(pNode->move);
pNode = pNode->parent.lock();
}
std::reverse(seqList.begin(), seqList.end());

remember4(seqList, mVirtualAns);
if (mVirtualAns.size() != 0) {
mVirtualOpen = true;
mVirtualMax = mVirtualAns.size();
mVirtualIndex = (mVirtualIndex + 1) % mVirtualMax;
showXuanDianPiece(mVirtualAns);
repaint();
}
}

void GoBoardWidget::clearXuanDian() {
closeVirtualStep();
repaint();
}

void GoBoardWidget::showXuanDianGraph() {
qDebug() << "showXuanDianGraph";
closeVirtualStep();
remember5(board, mVirtualAns);
if (mVirtualAns.size() != 0) {
mVirtualOpen = true;
mVirtualMax = mVirtualAns.size();
mVirtualIndex = (mVirtualIndex + 1) % mVirtualMax;
showXuanDianPiece(mVirtualAns);
repaint();
}
}

void GoBoardWidget::dfs(std::shared_ptr<SGFTreeNode> node, int stepN, std::vector<std::vector<Piece>> &res, std::vector<Piece> vec) {
vec.push_back(node->move);
// || stepN == 0
if (node->branches.size() == 0 || stepN <= 0) {
res.push_back(vec);
return;
}
for (auto r : node->branches) {
dfs(r, stepN - 1, res, vec);
}
}

void GoBoardWidget::showNextNStep(std::vector<std::vector<Piece>> &res) {
//将分支以多个方框并列显示在界面上侧
//按照胜率或者按照常用程度排列
if (res.size() == 0) {
std::cout << "no match" << std::endl;
return;
}
for (size_t i = 0; i < res.size(); i++) {
for (auto r : res[i]) {
std::cout << showPiece(r.row, r.col, r.color).toStdString() << " ";
}
std::cout << std::endl;
}
std::cout << std::endl;
}

void GoBoardWidget::showNextNStep2(std::vector<std::vector<Piece>> &res) {
//将分支以多个方框并列显示在界面上侧
//按照胜率或者按照常用程度排列
if (res.size() == 0) {
std::cout << "no match" << std::endl;
return;
}
else {
std::cout << "has " << res.size() << " type DS " << std::endl;
}
for (size_t i = 0; i < res.size(); i++) {
for (auto r : res[i]) {
std::cout << showPiece(r.row, r.col, r.color).toStdString() << " ";
}
std::cout << std::endl;
}
std::cout << std::endl;

DingShiShowWidget* dsList = new DingShiShowWidget;
dsList->setAttribute(Qt::WA_DeleteOnClose);
for (size_t i = 0; i < res.size(); i++) {
DingShiShow* ds = new DingShiShow(board, res[i]);
ds->setParent(dsList);
ds->showDS(i);
dsList->addItem(ds);
}
dsList->showDS();
}

void GoBoardWidget::showInVirtualPiece(std::vector<std::vector<Piece>> &res, int index) {
if (index < 0 || index >= (int)res.size()) {
return;
}
auto pieceSeq = res[index];
mVirtualBoard = zeroBoard;
int cnt = 1;
for (auto piece : pieceSeq) {
mVirtualBoard[piece.row][piece.col].color = piece.color;
mVirtualBoard[piece.row][piece.col].moveNumber = cnt++;
}
}

void GoBoardWidget::showXuanDianPiece(std::vector<std::vector<Piece>> &res) {
mVirtualBoard = zeroBoard;
int cnt = 1;
for (auto seq : res) {
auto piece = seq[0];
mVirtualBoard[piece.row][piece.col].color = piece.color;
mVirtualBoard[piece.row][piece.col].moveNumber = cnt++;
}
}

void GoBoardWidget::adjustColor(std::vector<std::vector<Piece>>& seqList) {
for (int i = 0; i < (int)seqList.size(); i++) {
for (int j = 0; j < (int)seqList[i].size(); j++) {
seqList[i][j].color = !seqList[i][j].color;
}
}
}

void GoBoardWidget::adjustColor(std::vector<Piece>& seqList) {
for (int j = 0; j < (int)seqList.size(); j++) {
seqList[j].color = !seqList[j].color;
}
}

void GoBoardWidget::symmetrization(std::vector<Piece>& seq) {
for (int i = 0; i < (int)seq.size(); i++) {
int tmp = seq[i].col;
seq[i].col = 18 - seq[i].row;
seq[i].row = 18 - tmp;
}
}

void GoBoardWidget::adjustResultOrigin(std::vector<std::vector<Piece>>& res, int rotate) {
for (int i = 0; i < (int)res.size(); i++) {
for (int j = 0; j < (int)res[i].size(); j++) {
if (rotate == BOTTOMRIGHT) {
res[i][j].col = 18 - res[i][j].col;
}
else if (rotate == TOPLEFT) {
res[i][j].row = 18 - res[i][j].row;
}
else if (rotate == TOPRIGHT) {
res[i][j].row = 18 - res[i][j].row;
res[i][j].col = 18 - res[i][j].col;
}
}
}
}

bool GoBoardWidget::addnewBranchDS(std::shared_ptr<SGFTreeNode> node, std::vector<Piece> &seq, int index) {
if (node == nullptr) {
return false;
}
while (index < (int)seq.size()) {
auto newNode = std::make_shared<SGFTreeNode>();
newNode->move = seq[index];
newNode->parent = node;
if (node->branches.size() == 0) {
newNode->moveNum = node->moveNum + 1;
}
else {
newNode->moveNum = 1;
}
node->branches.push_back(newNode);
node = newNode;
index++;
}
return true;
}

bool GoBoardWidget::addBranchDS(std::shared_ptr<SGFTreeNode> node, std::vector<Piece>& seq) {
int i = 0;
while (i < (int)seq.size()) {
bool has = false;
for (int j = 0; j < (int)node->branches.size(); j++) {
if (seq[i] == node->branches[j]->move) {
has = true;
node = node->branches[j];
i++;
break;
}
}
if (!has) {
//开始添加
//把seq[i] 添加到node下。
return addnewBranchDS(node, seq, i);
}
}
if (i == (int)seq.size()) {
//已完整匹配，已存在
qDebug() << "current DS has exists";
return false;
}
return true;
}

