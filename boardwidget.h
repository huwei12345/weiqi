#ifndef BOARD_WIDGET_H
#define BOARD_WIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QDebug>
#include <QTreeWidget>
#include <QVariant>
#include <QThread>
#include <cmath>
#include <algorithm>
#include <queue>
#include <stack>
#include <iostream>
#include <fstream>
#include <regex>
#include <set>

#include "dingshishow.h"
#include "dingshishowwidget.h"
#include "gamesettings.h"
#include "piece.h"
#include "sgfparser.h"
#include "timecontrol.h"

extern int dx[4];
extern int dy[4];
extern int ox[4];
extern int oy[4];

class TreeData {
public:
    std::weak_ptr<SGFTreeNode> node;
    int index;
};
Q_DECLARE_METATYPE(TreeData)

class GoBoardWidget : public QWidget {
    Q_OBJECT

public:
    explicit GoBoardWidget(QWidget *parent = nullptr);

    // ========== 嵌套类型 ==========
    class Filed {
    public:
        Filed() { qDebug() << "create Filed"; }
        ~Filed() { qDebug() << "delete Filed"; }
        void clear() {
            aceFiled.clear();
            roundFiled.clear();
            neighborFiled.clear();
        }
        int row;
        int color;
        int col;
        std::set<std::pair<int, int>> pieceFiled;
        std::vector<std::shared_ptr<Filed>> aceFiled;
        std::vector<std::shared_ptr<Filed>> roundFiled;
        std::vector<std::shared_ptr<Filed>> neighborFiled;
        int eyeSize = 0;
        int eyeCnt = 0;
        bool alived = false;
        int belong = -1; //空属于黑还是白 0黑 1白 2共
    };

    struct Region {
        int ownerColor;
        int liberties;
        std::vector<std::pair<int, int>> points;
    };

    // ========== 公共接口 ==========
    void printBoard();
    void setTransparent(QPixmap& pixmap, int level);
    bool isTryMode() { return mTryMode; }
    void setBAlways();
    void setWAlways();
    void setBWChange() { mPutPieceType = BWChange; }
    void forbidPut(bool r) { mForbidPut = r; }
    void clear();
    void clearJudge();
    void setUITree(QTreeWidget* widget) { pieceTree = widget; }
    void setCurrentPlayer(int color);
    void swapCurrentPlayer();
    int getCurrentPlayer() { return currentPlayer; }
    void ChangeShouShuState();
    std::shared_ptr<SGFTreeNode> getCurrentNode() { return historyNode; }

    // ========== 模式切换 ==========
    void openAIMode(bool open);
    void openTryMode(bool open);
    void refresh();
    void startChooseMode();
    void closeChooseMode() { mMode = moldMode; }
    void closeVirtualStep();

    // ========== 绘制与事件 ==========
protected:
    void paintEvent(QPaintEvent *event) override;
    void paintAIAnalyze(QPainter& painter, int gridSize);
    void updateVirtualMoveLabel(QPainter& painter, int gridSize, std::vector<std::vector<Piece>>& virtualBoard);
    void updateMoveLabel(QPainter& painter, int gridSize);
    void updateTrySeq(QPainter& painter, int gridSize);
    bool containCricle(int centerX, int centerY, int radus, int hoverX, int hoverY);

    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override { this->onKeyPressEvent(event); }

public:
    void onKeyPressEvent(QKeyEvent *event);
    bool onLeftClick(QMouseEvent *event);
    void onRightClick(QMouseEvent *event);
    void onLeftClickTry(QMouseEvent *event);
    void waitAIPutPiece();

    // ========== 棋盘工具 ==========
public:
    bool isValid(int x, int y) { return x >= 0 && x < BOARDWIDTH && y >= 0 && y < BOARDWIDTH; }
    bool isValid(Piece piece) { return piece.row >= 0 && piece.row < BOARDWIDTH && piece.col >= 0 && piece.col < BOARDWIDTH; }
protected:
    bool inCorner(int x, int y);
    bool inEdge(int x, int y);
    bool inCenter(int x, int y);

    // ========== 落子与提子 ==========
public:
    bool putPiece(std::shared_ptr<SGFTreeNode>& node, int OtherBranchPut, std::vector<std::vector<Piece>>& boarder);
    void putPiece(int row, int col, int color, std::vector<std::vector<Piece>>& boarder);
    bool putPiece(Piece piece);
    bool putPieceTry(int row, int col, int color);
    void delPiece(int row, int col);
    bool checkAllowPut(int row, int col, int color, std::vector<std::vector<Piece>>& boarder);
    int erasePiece(std::vector<std::vector<Piece>>& boarder, int row, int col, int (&safeBook)[19][19]);
    bool isOccupied(int row, int col);
    bool isOccupied(std::vector<std::vector<Piece>> &boarder, int row, int col);
    int eatChess(std::vector<std::vector<Piece>> &boarder, int row, int col, int color);

    // ========== 眼位判断 ==========
protected:
    bool judgeOneSpaceIsEye(std::vector<std::vector<Piece>> &boarder, int x, int y, int color);
    bool judgeTwoSpaceInCornerIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeTwoSpaceInEdgeIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeTwoSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeThreeSpaceInCornerIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeThreeSpaceInEdgeIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeThreeSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeFourSpaceInCornerIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeFourSpaceInEdgeIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeFourSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool judgeFiveOrMoreSpaceInCenterIsEye(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, int color);
    bool isEye(int x, int y, int color) { return isEye(board, x, y, color); }
    bool isEye(std::vector<std::vector<Piece>> & boarder, int x, int y, int color);
    int isEyes(std::set<std::pair<int, int>> &liberties);
    int isEyes(std::vector<std::vector<Piece>> & boarder, std::shared_ptr<Filed> spaceFiled);
    bool canBeEye();
    bool isAlive(std::set<std::pair<int, int>> &liberties);
    bool isAlive(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed);
    bool judgeJieZheng(std::vector<std::vector<Piece>>& boarder);

    // ========== 气与邻域 ==========
    int getAceOfPoint(std::vector<std::vector<Piece>>& boarder, int row, int col, int color);
    int getAceOfOnePoint(std::vector<std::vector<Piece>>& boarder, int row, int col);
    bool hasAceOfPeace(int row, int col, int color);
    bool hasDiff(std::vector<std::vector<Piece>> &boarder, int row, int col, int color);
    void getAllNeighbor(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<Piece>& ans);
    void getObliqueNeighbor(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<Piece>& ans, std::vector<Piece>& obAns);

    // ========== 连片与征子 ==========
    bool floodFill(int row, int col, std::vector<std::vector<bool>> &visited);
    bool floodFill(int x, int y, std::vector<std::vector<bool>>& visited, int& blackTerritory, int& whiteTerritory, std::set<std::pair<int, int>>& liberties);
    bool floodFill4(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties);
    bool floodFill5(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties);
    std::shared_ptr<Filed> floodFill7(std::vector<std::vector<Piece>> & boarder, int x, int y);
    bool ishukou(int row, int col, int color);
    bool canbeZhengzi(std::vector<std::vector<Piece>> & boarder, int row, int col);
    bool canbeZhengzi(int row, int col, int color, std::vector<std::vector<Piece>> & boarder);

    // ========== 终局判定与形式判断 ==========
public:
    void calculateScore();
    std::pair<int, int> calculateScore2(int index);
    void calcGame(std::vector<std::vector<Piece>> & boarder, bool firstTime);
    bool surround(std::vector<std::vector<Piece>> &boarder, int color, std::shared_ptr<Filed> ace);
    void getGameResult();
    bool isShuanghuoOrDead(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<std::shared_ptr<Filed>>& winResult, std::vector<std::shared_ptr<Filed>>& loseResult, std::vector<std::shared_ptr<Filed>>& balanceResult);
    void getFiledAndInner(std::shared_ptr<Filed> filed, std::vector<std::vector<std::shared_ptr<Filed>>> &indexMap);
    bool getBelongFiled(const std::set<std::pair<int, int>> &filedLiberties, std::vector<Filed> filedList, int& index);
    int countCapturedStones2(int color);
    bool bfs(int x, int y, int color, std::set<std::pair<int, int>>& group, std::set<std::pair<int, int>>& liberties, std::set<std::pair<int, int>>& eyes);
    void clearCalcResult();
    void showEndResult();
    void showJudgeCalc();
    void clearJudgeCalc();
    void initializeBoard();
    void identifyRegions();
    void calculateOwnership();
    bool r();
    bool v();
    void completeBoard(std::vector<std::vector<Piece>> &board, std::vector<std::vector<Piece>> &newBoard);
    void c();

    // ========== AI ==========
    void putAIPiece(Piece* piece);
    void showAnalyzeResult(const AnalyzeInfo& info);
    void stopAnalyze();

    // ========== SGF 操作 ==========
    int charToIndex(char c) { return c - 'a'; }
    char indexToChar(int index) { return 'a' + index; }
    QString colToChar(int col);
    bool showSGF(std::shared_ptr<SGFTreeNode> node, QTreeWidgetItem* parent, int compress, bool isBranch);
    void showTreeItem(std::shared_ptr<SGFTreeNode> node);
    void addFrontChild(QTreeWidgetItem* parent, QTreeWidgetItem* son);
    void compress(std::shared_ptr<SGFTreeNode> node);
    void treeCompress(std::shared_ptr<SGFTreeNode> node, QTreeWidgetItem* item);
    void clearRoot();
    void clearBranch(std::shared_ptr<SGFTreeNode>& node);
    bool readSGF(const std::string &filename);
    void parsesetupInfo(std::map<std::string, std::string> &setupInfo, GameSettings& mSetting);
    bool saveSGF(const std::string &filename);
    bool deleteSGFNode(std::shared_ptr<SGFTreeNode> node);
    bool deleteSGFTreeItem(QTreeWidgetItem* item);
    bool deleteSGFTreeItemGUI(QTreeWidgetItem* item, std::shared_ptr<SGFTreeNode> node);
    void printBoard2(std::vector<std::vector<Piece>> & boarder);
    void setMoveNum(std::shared_ptr<SGFTreeNode>& node, int OtherBranchPut);
    QTreeWidgetItem* makeTreeItem(std::shared_ptr<SGFTreeNode> node);
    bool isNodeDizi(std::shared_ptr<SGFTreeNode> node);

    // ========== 导航 ==========
    void jumptoPiece(std::shared_ptr<SGFTreeNode> node);
    std::shared_ptr<SGFTreeNode> jumptoPiece(int index);
    void passOnePiece();
    void undo();
    void redo();
    void undoTry();
    void redoTry();
    void selectPreviousItem();
    void selectNextItem();

    // ========== 定式系统 ==========
    bool loadDingShiBook(const std::string &filename);
    bool storeDingShiBook(std::string &filename);
    void getSeq(std::vector<Piece> pieceSeq, int index, std::vector<std::vector<Piece>>& res, std::vector<Piece> cur, int curColor, std::set<int> st);
    void getEverySeq2(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& pieceSeqList, int color);
    void reverseList(std::vector<std::vector<Piece>>& pieceSeqList);
    void getSeq2(std::vector<Piece> pieceSeq, int index, std::vector<std::vector<Piece>>& res, std::vector<Piece> cur, int curColor, std::set<int> st);
    void remember(int row, int col, std::vector<std::vector<Piece>>& ans) { remember(board, row, col, currentPlayer, mStepN, ans); }
    void remember(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);
    void remember2(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);
    void remember5(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& res);
    void remember3(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);
    void remember4(std::vector<Piece> seqList, std::vector<std::vector<Piece>>& res);
    void showXuanDian();
    void clearXuanDian();
    void showXuanDianGraph();
    void setSearchStep(int step) { mStepN = step; }
    void getNextStep(std::vector<Piece> & pieceSeq, std::shared_ptr<SGFTreeNode>& book, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);
    void getNextOneLevelStep(std::vector<Piece> & pieceSeq, std::shared_ptr<SGFTreeNode>& book, std::vector<std::vector<Piece>>& res);
    void dfs(std::shared_ptr<SGFTreeNode> node, int stepN, std::vector<std::vector<Piece>> &res, std::vector<Piece> vec);
    void showNextNStep(std::vector<std::vector<Piece>> &res);
    void showNextNStep2(std::vector<std::vector<Piece>> &res);
    void showInVirtualPiece(std::vector<std::vector<Piece>> &res, int index);
    void showXuanDianPiece(std::vector<std::vector<Piece>> &res);
    bool addDSintoBook();

private:
    void adjustColor(std::vector<std::vector<Piece>>& seqList);
    void adjustColor(std::vector<Piece>& seqList);
    void AdjustPosToLeftDown(std::vector<Piece>& seq, int& rotate);
    void symmetrization(std::vector<Piece>& seq);
    void adjustResultOrigin(std::vector<std::vector<Piece>>& res, int rotate);
    bool addnewBranchDS(std::shared_ptr<SGFTreeNode> node, std::vector<Piece> &seq, int index);
    bool addBranchDS(std::shared_ptr<SGFTreeNode> node, std::vector<Piece>& seq);

    // ========== 信号 ==========
signals:
    void playerChange(int currentPlayer);
    void getAIPiece(Piece piece, int color);
    void putOnePiece(Piece piece);
    void ChoosePieceNow(Piece piece);

    // ========== 成员变量 ==========
public:
    std::shared_ptr<SGFTreeNode> root;
    std::vector<std::vector<Piece>> board;
    std::map<std::string, std::string> setupInfo;
    int allNumber;
    int mStepN;
    bool mTryMode;
    PutPieceType mPutPieceType;
    int mTryColor;
    std::vector<Piece> mTryModeSeq;
    std::stack<std::vector<std::vector<Piece>>> undoTryStack;
    std::stack<std::vector<std::vector<Piece>>> redoTryStack;
    int seqIndex;
    bool PracticeMode = false;
    ShouShuState mShouShuState;
    bool hasCalc = false;
    std::set<std::pair<int, int>> filedLiberties;
    std::vector<std::vector<std::shared_ptr<Filed>>> indexMap;
    std::vector<std::shared_ptr<Filed>> whiteFiled;
    std::vector<std::shared_ptr<Filed>> blackFiled;
    std::vector<std::shared_ptr<Filed>> spaceFiled;
    std::set<std::shared_ptr<Filed>> aliveFiled;
    std::set<std::shared_ptr<Filed>> fuzzFiled;
    std::set<std::shared_ptr<Filed>> deadFiled;
    GameSettings mSetting;
    std::vector<std::vector<Piece>> mVirtualBoard;
    std::vector<std::vector<Piece>> mVirtualAns;
    QPixmap mVirBlackPiece;
    QPixmap mVirWhitePiece;
    bool mVirtualOpen;
    int mVirtualIndex;
    int mVirtualMax;
    int mVirtualRow;
    int mVirtualCol;
    int mVirtualColor;
    BoardModeType mMode;
    BoardModeType moldMode;
    bool waitAIFlag;
    bool mForbidPut;
    JudgeInfo *mJudgeInfo;
    AnalyzeInfo mCurrentAnalyze;
    std::vector<std::vector<int>> judgeCalcBoard;
    bool hasJudgeCalc;
    int ownership[19][19];
    std::vector<Region> regions;

private:
    int hoverRow;
    int hoverCol;
    int currentPlayer;
    QPixmap blackPiece;
    QPixmap whitePiece;
    std::vector<std::vector<Piece>> zeroBoard;
    std::vector<Piece> pieceSeq;
    std::shared_ptr<SGFTreeNode> historyNode;
    int moveNumber;
    int blackEaten;
    int whiteEaten;
    std::vector<std::pair<int, int>> blackLiberties;
    std::vector<std::pair<int, int>> whiteLiberties;
    std::vector<std::pair<int, int>> eatenNowList;
    float tiemu;
    SGFParser sgfParser;
    QTreeWidget* pieceTree;
    std::map<std::shared_ptr<SGFTreeNode>, QTreeWidgetItem*> treeItemMap;
    std::shared_ptr<SGFTreeNode> DingShiBook;
    std::map<std::string, std::string> DingShiSetupInfo;
    std::string mDingShiBookPath;
};

#endif
