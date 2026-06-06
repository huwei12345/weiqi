#include "boardwidget.h"

// 终局判定与形式判断：BFS、floodFill、眼位判断、气计算、区域归属、目数计算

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
// ============================================================
// 以下函数从 boardwidget.h 移出
// ============================================================

bool GoBoardWidget::judgeTwoSpaceInCornerIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
//已知这个空在角上
//2空在角上，且周围基准3位都是同色，至少是后手眼，算作眼
std::vector<Piece> neighbor;
getAllNeighbor(boarder, filed, neighbor);
size_t i = 0;
for (i = 0; i < neighbor.size(); i++) {
if (neighbor[i].color != color) {
break;
}
}
if (i >= neighbor.size()) {
return true;
}
else {
return false;
}
}

bool GoBoardWidget::judgeTwoSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
//二空再中腹
std::vector<Piece> ans;
//如果是在中腹，基准的6个必须是黑色，斜边如果有>=3个就是假的，如果是2个就是眼
getAllNeighbor(boarder, filed, ans);
for (auto r : ans) {
if (r.color != color) {
return false;
}
}

std::vector<Piece> obAns;
getObliqueNeighbor(boarder, filed, ans, obAns);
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

bool GoBoardWidget::judgeFourSpaceInCornerIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
std::vector<Piece> neighbor;
getAllNeighbor(boarder, filed, neighbor);
size_t i = 0;
for (i = 0; i < neighbor.size(); i++) {
if (neighbor[i].color != color) {
break;
}
}
if (i >= neighbor.size()) {
return true;
}
else {
return false;
}
}

bool GoBoardWidget::judgeFiveOrMoreSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color) {
std::vector<Piece> ans;
//如果是在中腹，基准的6个必须是黑色，斜边如果有>=3个就是假的，如果是2个就是眼
getAllNeighbor(boarder, filed, ans);
for (auto r : ans) {
if (r.color != color) {
return false;
}
}
//且周围都是同色
return true;
}

int GoBoardWidget::isEyes(std::set<std::pair<int, int>> &liberties) {
//以前的做法
int bEye = 0;
int wEye = 0;
for (auto p : liberties) {
if (judgeOneSpaceIsEye(board, p.first, p.second, 0)) {
bEye++;
}
if (judgeOneSpaceIsEye(board, p.first, p.second, 1)) {
wEye++;
}
qDebug() << "isEyes " << p.first << p.second;
}
if (bEye != 0 && wEye != 0) {
qDebug() << "bCnt " << bEye << " wCnt " << wEye;
return 0;//都不是
}
else if (bEye > 0) {
return liberties.size();
}
else if (wEye > 0) {
return 0 - (int)liberties.size();
}
return 0;
}

int GoBoardWidget::isEyes(std::vector<std::vector<Piece>> & boarder, std::shared_ptr<Filed> spaceFiled) {
auto &liberties = spaceFiled->pieceFiled;
if (isEye(boarder, liberties.begin()->first, liberties.begin()->second, 0)) {
return liberties.size();
}
if (isEye(boarder, liberties.begin()->first, liberties.begin()->second, 1)) {
return 0 - (int)liberties.size();
}
return 0;
}

bool GoBoardWidget::isAlive(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed) {
//游戏终局除了双活的情况。一个空要么是黑的眼，要么是白的眼，如果无法判定，说明这个空没下完，无法点目。
int count = 0;
int size = 0;
int maxSize = 0;
for (auto &p : filed->aceFiled) {
size = isEyes(boarder, p);
if (filed->color == 1) {
size = -size;
}
if (size > 0) {
count++;
p->belong = filed->color;
}
maxSize = std::max(maxSize, size);
}
filed->eyeSize = maxSize;
filed->eyeCnt = count;
if (maxSize >= 5) {
return true;
}
if (count >= 2) {
return true;
}
return false;
}

bool GoBoardWidget::judgeJieZheng(std::vector<std::vector<Piece>>& boarder) {
qDebug() << "jiezheng start";
if (mTryMode) {
return true;
}
//TODO: 三劫循环应看6手之前 四届循环看8手之前。
//SGFTreeNode* node = historyNode;
auto p = historyNode->parent.lock();
if (p == nullptr) {
return true;
}
std::vector<std::vector<Piece>>& boardp = p->boardHistory;
bool equal = true;
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
if (boardp[i][j].color != boarder[i][j].color) {
equal = false;
break;
}
}
}

//前前手相等，不能下
if (equal == true) {
return false;
}
return true;
}

int GoBoardWidget::getAceOfOnePoint(std::vector<std::vector<Piece>>& boarder , int row, int col) {
int cnt = 0;
for (int i = 0; i < 4; i++) {
int nx = row + dx[i];
int ny = col + dy[i];
if (boarder[nx][ny].color == 2) {
cnt++;
}
}
return cnt;
}

bool GoBoardWidget::hasAceOfPeace(int row, int col, int color) {
//可优化
return getAceOfPoint(board, row, col, color) > 0;
}

bool GoBoardWidget::hasDiff(std::vector<std::vector<Piece>> &boarder, int row, int col, int color) {
bool flag = false;
for (int i = 0; i < 4; i++) {
if (row + dx[i] >= 0 && row + dx[i] < 19 && col + dy[i] >= 0 && col + dy[i] < 19
&& boarder[row + dx[i]][col + dy[i]].color != color) {
flag = true;
break;
}
}
return flag;
}

int GoBoardWidget::eatChess(std::vector<std::vector<Piece>> &boarder, int row, int col, int color) {
auto &newBoard = boarder;
qDebug() << showPiece(row, col, color);
newBoard[row][col].color = color;
//int ace = getAceOfPoint(newBoard, row, col, color);
int eatenNum = 0;
int safeBook[19][19];
for (int i = 0; i < 4; i++) {
if (row + dx[i] >= 0 && row + dx[i] < 19 && col + dy[i] >= 0 && col + dy[i] < 19
&& newBoard[row + dx[i]][col + dy[i]].color == !color) {
int num = getAceOfPoint(newBoard, row + dx[i], col + dy[i], newBoard[row + dx[i]][col + dy[i]].color);
if (num == 0) {
//删掉这一片
eatenNum += erasePiece(newBoard, row + dx[i], col + dy[i], safeBook);
}
}
}

board = newBoard;
return eatenNum;
}

void GoBoardWidget::calculateScore() {
getGameResult();
repaint();
return;
}

bool GoBoardWidget::surround(std::vector<std::vector<Piece>> &boarder, int color, std::shared_ptr<Filed> ace) {
for (auto p : ace->pieceFiled) {
for (int i = 0; i < 4; i++) {
int nx = p.first + dx[i];
int ny = p.second + dy[i];
if (isValid(nx, ny)) {
if (boarder[nx][ny].color == !color && boarder[nx][ny].color != 2) {
return false;
}
}
}
}
return true;
}

bool GoBoardWidget::getBelongFiled(const std::set<std::pair<int, int>> &filedLiberties, std::vector<Filed> filedList, int& index) {
//如果这些气和某些区域相邻，那么判断这个气是否某个区域的眼。
Q_UNUSED(filedLiberties)
Q_UNUSED(filedList)
Q_UNUSED(index)
return true;
}

bool GoBoardWidget::floodFill(int row, int col, std::vector<std::vector<bool>> &visited) {
filedLiberties.clear();
if (!isValid(row, col)) {
return false;
}
int territory[3] = {0};
std::set<std::pair<int, int>> liberties;
if (board[row][col].color == 2) {
floodFill5(row, col, visited, territory, filedLiberties);
//调试顺便判断一下是属于哪个颜色的眼，还是不是眼
int ret = isEyes(filedLiberties);
if (ret == 0) {
qDebug() << "not Eye";
}
else {
qDebug() << showPiece(row, col, 2) << (ret > 0 ? " is BEye" : "is WEye");
}
}
else {
floodFill4(row, col, visited, territory, filedLiberties);
}
qDebug() << "blackTerritory " << territory[0] << " whiteTerritory " << territory[1] << "spaceTerritory" << territory[2];
repaint();
return true;
}

bool GoBoardWidget::floodFill(int x, int y, std::vector<std::vector<bool>>& visited, int& blackTerritory, int& whiteTerritory, std::set<std::pair<int, int>>& liberties) {
std::stack<std::pair<int, int>> stack;
stack.push({x, y});
visited[x][y] = true;
bool isBordered = true;  // 检查该区域是否被边界围住
while (!stack.empty()) {
std::pair<int, int> pos = stack.top();
stack.pop();
liberties.insert({pos.first, pos.second});
for (int i = 0; i < 4; i++) {
int newX = pos.first + dx[i], newY = pos.second + dy[i];
if (isValid(newX, newY)) {
if (board[newX][newY].color == 2 && visited[newX][newY] == false) {
stack.push({newX, newY});
visited[newX][newY] = true;
} else if (board[newX][newY].color == 0) {
blackTerritory++;
} else if (board[newX][newY].color == 1) {
whiteTerritory++;
}
}
}
}
return isBordered;
}

void GoBoardWidget::getAllNeighbor(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<Piece>& ans) {
for (auto space : filed->pieceFiled) {
for (int i = 0; i < 4; i++) {
int nx = space.first + dx[i];
int ny = space.second + dy[i];
if (isValid(nx, ny)) {
if (boarder[nx][ny].color != 2) {
//set
if (std::find(ans.begin(), ans.end(), boarder[nx][ny]) == ans.end()) {
ans.push_back(boarder[nx][ny]);
}
}
}
}
}
}

void GoBoardWidget::getObliqueNeighbor(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<Piece>& ans, std::vector<Piece>& obAns) {
for (auto space : filed->pieceFiled) {
for (int i = 0; i < 4; i++) {
int nx = space.first + ox[i];
int ny = space.second + oy[i];
if (isValid(nx, ny)) {
if (boarder[nx][ny].color != 2) {
//set
if (std::find(ans.begin(), ans.end(), boarder[nx][ny]) == ans.end()
&& std::find(obAns.begin(), obAns.end(), boarder[nx][ny]) == obAns.end()) {
obAns.push_back(boarder[nx][ny]);
}
}
}
}
}
}

bool GoBoardWidget::ishukou(int row, int col, int color) {
if (board[row][col].color != 2) {
return false;
}
int hukou = 0;
for (int i = 0; i < 4; i++) {
int nx = row + dx[i];
int ny = col + dy[i];
if (!isValid(nx, ny)) continue;
if (board[nx][ny].color == color) {
hukou++;
}
}
if (hukou >= 3) {
return true;
}
return false;
}

bool GoBoardWidget::canbeZhengzi(std::vector<std::vector<Piece>> & boarder, int row, int col) {
int color = boarder[row][col].color;
int ace = getAceOfPoint(boarder, row, col, color);
if (ace <= 1) {
return true;
}
if (ace > 2) {
return false;
}
std::vector<std::vector<Piece>> bod = boarder;
return canbeZhengzi(row, col, color, bod);
}

void GoBoardWidget::showEndResult() {
auto result = mJudgeInfo->judgeWhiteWin;
if (result > 0.0) {
qDebug() << "White Win : " << result << " TERRITORY";
}
else {
qDebug() << "Black Win : " << -result << " TERRITORY";
}
}

void GoBoardWidget::showJudgeCalc() {
auto result = mJudgeInfo->whiteOwnership;
hasJudgeCalc = true;
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
if (result[i][j] > 0.9) {
judgeCalcBoard[i][j] = 1;
mJudgeInfo->whiteground++;
}
else if (result[i][j] < -0.9) {
judgeCalcBoard[i][j] = 0;
mJudgeInfo->blackground++;
}
else {
judgeCalcBoard[i][j] = 2;
}
}
}
repaint();
}

void GoBoardWidget::clearJudgeCalc() {
judgeCalcBoard.assign(BOARDWIDTH, std::vector<int>(BOARDWIDTH, 0));
hasJudgeCalc = false;
mJudgeInfo->reset();
}

void GoBoardWidget::clearJudge() {
blackLiberties.clear();
whiteLiberties.clear();
eatenNowList.clear();
repaint();
}

void GoBoardWidget::initializeBoard() {
for (int i = 0; i < BOARDWIDTH; ++i) {
for (int j = 0; j < BOARDWIDTH; ++j) {
board[i][j].color = 2;
ownership[i][j] = 2;
}
}
}

void GoBoardWidget::calculateOwnership() {
for (int i = 0; i < BOARD_SIZE; ++i) {
for (int j = 0; j < BOARD_SIZE; ++j) {
ownership[i][j] = 2;
}
}

for (const auto& region : regions) {
for (const auto &r : region.points) {
int x = r.first;
int y = r.second;
for (int k = 0; k < 4; k++) {
int nx = x + dx[k];
int ny = y + dy[k];

if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
if (board[nx][ny].color == 2) {
if (ownership[nx][ny] == 2) {
ownership[nx][ny] = region.ownerColor;
}
}
}
}
}
}
}

bool GoBoardWidget::r() {
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
ownership[i][j] = 2;
}
}
identifyRegions();
calculateOwnership();
return true;
}

bool GoBoardWidget::v() {
for (int i = 0; i < 19; i++) {
for (int j = 0; j < 19; j++) {
ownership[i][j] = 2;
}
}
regions.clear();
return true;
}

void GoBoardWidget::completeBoard(std::vector<std::vector<Piece>> &board, std::vector<std::vector<Piece>> &newBoard) {
Q_UNUSED(board)
Q_UNUSED(newBoard)
//考虑每一片棋的辐射范围
//形式判断采用补全棋盘的方式，如果是厚势，那么斜45°补全。
//如果是拆二拆三，采用向下补全。
//然后调用终局判定函数。
//吸引力 磁力 辐射
}

void GoBoardWidget::c() {
auto newBoard = zeroBoard;
completeBoard(board, newBoard);
if (hasCalc == false) {
calcGame(board, false);
hasCalc = true;
}
else {
hasCalc = false;
clearCalcResult();
return;
}
}

