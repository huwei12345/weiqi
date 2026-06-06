#ifndef BOARD_WIDGET_H
#define BOARD_WIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QMouseEvent>
#include <QDebug>
#include <cmath>
#include <algorithm>
#include <queue>
#include <stack>
#include <iostream>
#include <fstream>
#include <regex>
#include <set>
#include <QTreeWidget>
#include <QVariant>
#include "dingshishow.h"
#include "dingshishowwidget.h"
#include "gamesettings.h"
#include "piece.h"
#include "sgfparser.h"
#include "timecontrol.h"
#include <QThread>
#include <algorithm>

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


    class Filed {
    public:
        Filed() {
            qDebug() << "create Filed";
        }
        ~Filed() {
            qDebug() << "delete Filed";
        }
        void clear() {
            aceFiled.clear();
            roundFiled.clear();
            neighborFiled.clear();
        }
        int row;
        int col;
        int color;
        std::set<std::pair<int, int>> pieceFiled;
        std::vector<std::shared_ptr<Filed>> aceFiled;
        std::vector<std::shared_ptr<Filed>> roundFiled;
        std::vector<std::shared_ptr<Filed>> neighborFiled;
        int eyeSize = 0;
        int eyeCnt = 0;
        bool alived = false;
        int belong = -1; //空属于黑还是白 0黑 1白 2共
    };

    // 打印棋盘（调试用）
    void printBoard();

    //设置图片透明度
    void setTransparent(QPixmap& pixmap, int level);

    bool isTryMode() {
        return mTryMode;
    }

    void setBAlways();

    void setWAlways();

    void setBWChange() {
        mPutPieceType = BWChange;
    }

    void forbidPut(bool r) {
        mForbidPut = r;
    }
protected:
    void paintEvent(QPaintEvent *event) override;


    void paintAIAnalyze(QPainter& painter, int gridSize);

    bool containCricle(int centerX, int centerY, int radus, int hoverX, int hoverY);

    void updateVirtualMoveLabel(QPainter& painter, int gridSize, std::vector<std::vector<Piece>>& virtualBoard);
    void updateMoveLabel(QPainter& painter, int gridSize);
    void updateTrySeq(QPainter& painter, int gridSize);

public:
    // 判断位置是否合法
    bool isValid(int x, int y) {
        return x >= 0 && x < BOARDWIDTH && y >= 0 && y < BOARDWIDTH;
    }

    bool isValid(Piece piece) {
        return piece.row >= 0 && piece.row < BOARDWIDTH && piece.col >= 0 && piece.col < BOARDWIDTH;
    }
protected:
    bool inCorner(int x, int y);

    bool inEdge(int x, int y);

    bool inCenter(int x, int y);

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

    bool isEye(int x, int y, int color) {
        return isEye(board, x, y, color);
    }

    // TODO:目前也只能粗略判断1-4空的眼，5空以上被单色围住默认是眼。如果不是，判断每一个空是不是眼
    //没有考虑空中可能有异色子的情况，没有考虑气和打吃、倒扑可能存在的情况，正确方式还是在一个小区域里进行暴力博弈。
    bool isEye(std::vector<std::vector<Piece>> & boarder, int x, int y, int color);

    int isEyes(std::set<std::pair<int, int>> &liberties);

    int isEyes(std::vector<std::vector<Piece>> & boarder, std::shared_ptr<Filed> spaceFiled);

    //当不是眼时，判断是否能一手棋做成眼
    bool canBeEye();

    //判断某块棋能否活棋，1.具备两眼。 2.具备一眼，并能一手再做一眼 (3.可以通过对杀将对手杀死.)
    //不能活棋 1.无眼 2.具备一眼，但不能一手棋再做一眼
    bool isAlive(std::set<std::pair<int, int>> &liberties);


    //判断某块棋能否活棋，1.具备两眼。 2.具备一眼，并能一手再做一眼 (3.可以通过对杀将对手杀死.)
    //不能活棋 1.无眼 2.具备一眼，但不能一手棋再做一眼
    bool isAlive(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed);

    bool judgeJieZheng(std::vector<std::vector<Piece>>& boarder);

    //大眼
    //1空 可能有眼 可能没眼
    //2空 可能没眼，可能后手眼，可能先手眼。
    //3空 可能没眼，可能有先手1眼，可能有后手一眼。
    // 4空：只有一种情况没眼，就是4空是一个正方，四角都是白棋，其他至少是后手眼。   还有一种，草帽四，可能没眼。
    // 5空：一定有一眼
    //DONE:数气
    //对于要数空的需求不能调用这个函数，这个函数要改回来！！！！！！！！！！！！！！！！！！！！！！
    int getAceOfPoint(std::vector<std::vector<Piece>>& boarder , int row, int col, int color);

    //判断这个点四周有几个空
    int getAceOfOnePoint(std::vector<std::vector<Piece>>& boarder , int row, int col);

    bool hasAceOfPeace(int row, int col, int color);

    //将要放入的棋子的颜色
    //可以假设将此子作为另一个颜色的子，如果加上这个子后，这部分是没气，那么是提子

    //判断一个子周围4个是否有异色
    bool hasDiff(std::vector<std::vector<Piece>> &boarder, int row, int col, int color);


    int eatChess(std::vector<std::vector<Piece>> &boarder, int row, int col, int color);

    //删除此子连片的子，已确保这片棋是0气的
    int erasePiece(std::vector<std::vector<Piece>>& boarder, int row, int col, int (&safeBook)[19][19]);

    bool checkAllowPut(int row, int col, int color, std::vector<std::vector<Piece>>& boarder);

    bool putPiece(std::shared_ptr<SGFTreeNode>& node, int OtherBranchPut, std::vector<std::vector<Piece>>& boarder);

    void putPiece(int row, int col, int color, std::vector<std::vector<Piece>>& boarder);

    bool putPieceTry(int row, int col, int color);

    void delPiece(int row, int col);
    //改造putPiece，在落子时可以在TreeWidget上添加
    //添加的N种情况：
    // 1. 当前节点没有其他分支，直接在当前节点的move添加，并更新history
    // 2. 当前节点已有分支或者move后续， 那么作为一个分支，但这样需要拆分SGFNode，因为它在move的中间断开了
    //所以需要重构SGFTree，不能已vector作为数据，而应以一个Piece作为节点。
    //先重构完再考虑

    void setMoveNum(std::shared_ptr<SGFTreeNode>& node, int OtherBranchPut);

    //这个具体的排列逻辑还是要理一下
    QTreeWidgetItem* makeTreeItem(std::shared_ptr<SGFTreeNode> node);


    bool isNodeDizi(std::shared_ptr<SGFTreeNode> node);

    /*
     *原则是不要产生误解，当一个节点除了嫡子之外，还有其他分支时，其他分支都作为(可展开状态）。
     * 当一个节点只有嫡子时，可与嫡子并列，（但若该节点作为可展开状态时，嫡子作为子）
     * 其实以上逻辑是通用的，并不分顶层还是非顶层，因为把root节点也算在内了。但multigo事实上把主线做了区分。
     *
    1.当顶层时，嫡分支直接保持顶层。 庶分支在二层。
    2.非顶层时，嫡分支保持原层。庶分支在在下一层。
    3.当某节点为独子分支时，整个分支在下一层。
    4.当某节点为非独子分支时，整个分支以分支的第一个节点为头，其余节点以这个节点为父展开。
    5.当某节点由独自变为非独子时，将当前节点压缩，
    6.当某节点由非独子变为独子时，将释放节点。
    */
    //仅tree显示修改，不改变SGFTreeNode内部结构
    void showTreeItem(std::shared_ptr<SGFTreeNode> node);

    void addFrontChild(QTreeWidgetItem* parent, QTreeWidgetItem* son);
    //单纯压缩一个节点，之前node和之后的节点为顺序分支关系，现在要以node节点为一个节点，压缩这个分支
    void compress(std::shared_ptr<SGFTreeNode> node);
    void treeCompress(std::shared_ptr<SGFTreeNode> node, QTreeWidgetItem* item);

    void onLeftClickTry(QMouseEvent *event);

    bool putPiece(Piece piece);

    bool onLeftClick(QMouseEvent *event);

    void onRightClick(QMouseEvent *event);

    void mousePressEvent(QMouseEvent *event);

    void waitAIPutPiece();


    void mouseMoveEvent(QMouseEvent *event);

public:
    void putAIPiece(Piece* piece);

    void jumptoPiece(std::shared_ptr<SGFTreeNode> node);

    std::shared_ptr<SGFTreeNode> jumptoPiece(int index);

    void passOnePiece();


    void undo();

    // 重做撤销的操作
    //未考虑分支变化，只考虑主变化
    void redo();


    void undoTry();

    void redoTry();

    void selectPreviousItem();

    void selectNextItem();

public:
        // 捕获按键事件
        void onKeyPressEvent(QKeyEvent *event);

    void wheelEvent(QWheelEvent *event);

        void keyPressEvent(QKeyEvent *event) override {
          this->onKeyPressEvent(event);  // 转发按键事件到棋盘
        }



public:
    //计算胜负
    // 计算并输出胜负和数目
    void calculateScore();

    void clearCalcResult();

    //终局判定,中国规则
    void calcGame(std::vector<std::vector<Piece>> & boarder, bool firstTime);

    //这片区域如果周围都是由这块活棋包围的，
    bool surround(std::vector<std::vector<Piece>> &boarder, int color, std::shared_ptr<Filed> ace);

    void getGameResult();

    //result存储哪些棋块赢了，哪块棋输了
    bool isShuanghuoOrDead(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<std::shared_ptr<Filed>>& winResult, std::vector<std::shared_ptr<Filed>>& loseResult, std::vector<std::shared_ptr<Filed>>& balanceResult);

    //获取这块棋围起来的区域，以及它本身。
    //由于已经终局，不考虑单官，所有的空要么是双活，要么必然属于一方
    //但是死子也是一个片，死子调用这个函数会把所有的空也获取到的，这时候还是要判断是否是死子，或者就用之前的比子法。
    void getFiledAndInner(std::shared_ptr<Filed> filed, std::vector<std::vector<std::shared_ptr<Filed>>> &indexMap);

    bool getBelongFiled(const std::set<std::pair<int, int>> &filedLiberties, std::vector<Filed> filedList, int& index);

    bool floodFill(int row, int col, std::vector<std::vector<bool>> &visited);

    //空白旁既有黑又有白不算目数，或者不能进行数子
    // Flood fill 计算区域的围棋
    bool floodFill(int x, int y, std::vector<std::vector<bool>>& visited, int& blackTerritory, int& whiteTerritory, std::set<std::pair<int, int>>& liberties);

    void getAllNeighbor(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<Piece>& ans);

    //只返回同色或者异色，空白不返回
    void getObliqueNeighbor(std::vector<std::vector<Piece>> &boarder, std::shared_ptr<Filed> filed, std::vector<Piece>& ans, std::vector<Piece>& obAns);
    bool ishukou(int row, int col, int color);
    //判断某点子是否能被征吃死
    //TODO:待实现征子
    //这还是很难的，应该考虑将白棋作为1片，征子开始，白棋始终作为片存在，黑棋基本作为单子存在，当然有偶然连接。
    //这是1块白棋和多块黑棋之间的只有1个喘息机会的对决。过程中，白棋行子时，一定只有1气。黑棋行子时，白棋有2气。
    //白棋行子，可以将1气的部分长出来，也可以将周围黑棋中只有1气的子提掉。
    //但提掉黑子，不一定能消除征子，却可能导致征子方向改变，或者滚打包收。
    //如果白气能在某种情况下落子后，能有3气，那么一定不会被征死。
    //如果有两个黑块被吃，那么一定不能征死。
    bool canbeZhengzi(std::vector<std::vector<Piece>> & boarder, int row, int col);

    bool canbeZhengzi(int row, int col, int color, std::vector<std::vector<Piece>> & boarder);

    //能整体连片，能推理两块棋是否相连。
    bool floodFill4(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties);

    //对空白进行连片
    bool floodFill5(int x, int y, std::vector<std::vector<bool>>& visited, int territory[3], std::set<std::pair<int, int>>& liberties);


    //对这一点进行连片
    std::shared_ptr<Filed> floodFill7(std::vector<std::vector<Piece>> & boarder, int x, int y);

    // 计算被提取的棋子数量
    int countCapturedStones2(int color);

public:
    //形式判断
    // 广度优先搜索（BFS）来检查一个棋块
    //传入的是一个有颜色的棋子
    //group : 返回棋块总体
    //liberties 返回棋块的外气和内气
    bool bfs(int x, int y, int color, std::set<std::pair<int, int>>& group, std::set<std::pair<int, int>>& liberties, std::set<std::pair<int, int>>& eyes);

    // 计算并输出棋局的目数
    //形式判断
    std::pair<int, int> calculateScore2(int index);

    void showEndResult();

    void showAnalyzeResult(const AnalyzeInfo& info);

    void stopAnalyze();
    void showJudgeCalc();

    void clearJudgeCalc();
public:
    //读取棋谱

    // 将坐标从 'a' 到 's' 转换为棋盘索引
    int charToIndex(char c) {
        return c - 'a';  // 'a' 转为 0, 'b' 转为 1, ..., 's' 转为 18
    }
    // 将坐标从 0 到 18 转换为 'a' 到 's'
    char indexToChar(int index) {
        return 'a' + index;  // 0 -> 'a', 1 -> 'b', ..., 18 -> 's'
    }

    QString colToChar(int col);
    //顶层
    bool showSGF(std::shared_ptr<SGFTreeNode> node, QTreeWidgetItem* parent, int compress, bool isBranch);


    void clearRoot();

    void clearBranch(std::shared_ptr<SGFTreeNode>& node);
    // 读取 .sgf 文件并解析棋谱
    bool readSGF(const std::string &filename);

    void parsesetupInfo(std::map<std::string, std::string> &setupInfo, GameSettings& mSetting);

    bool saveSGF(const std::string &filename);

    bool deleteSGFNode(std::shared_ptr<SGFTreeNode> node);


public:
    //slot deleteItem
    //删除节点有些问题，当删除的是主分支时：感觉是应该把所有分支都删掉，因为主分支如果不删，删1个子对后续棋局造成了极大的影响。比如提子，比如黑白，比如劫争
    //还是都删好
    bool deleteSGFTreeItem(QTreeWidgetItem* item);

    //只操作treeWidget
    bool deleteSGFTreeItemGUI(QTreeWidgetItem* item, std::shared_ptr<SGFTreeNode> node);

    // 打印棋盘 test BW
    void printBoard2(std::vector<std::vector<Piece>> & boarder);

public:
    void clear();
    void clearJudge();

    void setUITree(QTreeWidget* widget) {
        pieceTree = widget;
    }


public:
    bool loadDingShiBook(const std::string &filename);

    bool storeDingShiBook(std::string &filename);

    //A B C
    //A C B
    //B A C
    //B C A
    //C A B
    //C B A
    //n!
    //row col color 下一招准备下的位置
    //stepN 准备获取后续stepN招
    //定时不要超过25步，否则复杂度极大
    //获取当前棋盘已放置棋子的所有顺序pieceSeqList
    //color当前谁走
    //不可识别守角定式版本
//    void getEverySeq(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& pieceSeqList, int color) {
//        std::vector<Piece> pieceSeq;
//        for (int i = 0; i < BOARDWIDTH; i++) {
//            for (int j = 0; j < BOARDWIDTH; j++) {
//                if (boarder[i][j].color != 2) {
//                    pieceSeq.push_back(boarder[i][j]);
//                }
//            }
//        }
//        printBoard2(boarder);
//        qDebug() << pieceSeq[0].row << " " << pieceSeq[0].col;
//        qDebug() << showPiece(pieceSeq[0]);
//        color = pieceSeq.size() % 2 == 0? color : !color;
//        int n = 0;
//        std::set<int> st;
//        std::vector<Piece> seq;
//        getSeq(pieceSeq, n, pieceSeqList, seq, color, st);
//        for (auto r : pieceSeqList) {
//            std::cout << "seq: ";
//            for (auto x : r) {
//                std::cout << showPiece(x).toStdString() + " ";
//            }
//            std::cout << std::endl;
//        }
//    }


    void getSeq(std::vector<Piece> pieceSeq, int index, std::vector<std::vector<Piece>>& res, std::vector<Piece> cur, int curColor, std::set<int> st);

    //顺序可能不一定是一黑一白，可能有守角定式（黑先连下2-3手），就是说推断到最前后只剩黑或者只剩白的情况也要继续添加？
    //规定守角定式最多在黑开局的情况下。前边再多2手黑棋。也就是最多3子守角，白棋开始破空。
    //如何判断前2手是哪两手
    //方式1对多出的N手棋进行标定顺序。
    //方式2 不允许一方多余另一方4子。最多三子，降低复杂度
    //不影响定式添加，只影响定式搜索。
    //另外最好搜索局面不要超过12手  12! / 2 ? 接近int上限
    void getEverySeq2(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& pieceSeqList, int color);
    void reverseList(std::vector<std::vector<Piece>>& pieceSeqList);

    void getSeq2(std::vector<Piece> pieceSeq, int index, std::vector<std::vector<Piece>>& res, std::vector<Piece> cur, int curColor, std::set<int> st);


    void remember(int row, int col, std::vector<std::vector<Piece>>& ans) {
        remember(board, row, col, currentPlayer, mStepN, ans);
    }

    //无法处理打劫问题，只能根据当前盘面与当前落子点和颜色推断如何下（依据是定式库）。
    //最好做多个小图显示，或者将第一手以虚子显示。然后逐渐补齐。
    void remember(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);


    //同remember，但只获取结果，不进行显示
    void remember2(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);


    //按截图做定式选点功能，只要第一步
    void remember5(std::vector<std::vector<Piece>> &boarder, std::vector<std::vector<Piece>>& res);

    //按historyNode到root这一段，加上当前的[row, col color]为前缀，在定式书中搜索，另一种需要，与图像搜索应让用户进行选择
    void remember3(std::vector<std::vector<Piece>> &boarder, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);


    //按说不用按historyNode序列也可以获取选点，只获取一层选点
    void remember4(std::vector<Piece> seqList, std::vector<std::vector<Piece>>& res);

    //目前是按historyNode做的，也可以按截图内容做
    void showXuanDian();

    void clearXuanDian();

    //根据棋盘盘面或者截图来的盘面进行定式选点（1步）
    void showXuanDianGraph();
    void setSearchStep(int step) {
        mStepN = step;
    }

    //已知一种确定的顺序pieceSeq
    //已知下一步要下在哪
    //获取stepN步分支，存入res
    //res  num个stepN步分支
    //另外考虑，不同方向，不同角，对称位置，其实是同一种
    //也就是每个Node对应一个piece，和N个branch,其实像前缀树
    //row col color 当前准备下的位置
    //匹配规则完善逻辑 旋转 对称 黑白 4 * 2 * 2 = 16，得到结果后再翻转回来,还要筛出相同项（或者在入库时就统一在左下放置并筛出相同，然后记录变换） (定位) ->废弃
    //TOSEE: 存的时候统一旋转位置放在左下，然后对称放两种。搜索的时候转化到左下就行了，结果再转化过去就行了
    //如何判断需要旋转，如果60%的棋子在左上右上右下，那么需要转换到左下，存的时候先正常存，再col row存一次
    //需要判断当前局面的位置，然后记录转化步骤，顺时针转90 180 270，然后得到结果后再将结果逆时针转90 180 270，然后显示。习题也可以这样借鉴。
    void getNextStep(std::vector<Piece> & pieceSeq, std::shared_ptr<SGFTreeNode>& book, int row, int col, int color, int stepN, std::vector<std::vector<Piece>>& res);


    void getNextOneLevelStep(std::vector<Piece> & pieceSeq, std::shared_ptr<SGFTreeNode>& book, std::vector<std::vector<Piece>>& res);

    void dfs(std::shared_ptr<SGFTreeNode> node, int stepN, std::vector<std::vector<Piece>> &res, std::vector<Piece> vec);

    //最多显示20种，所以应当先将stepN调小，越往后越大，前边变化多，后边变化少,仅打印
    void showNextNStep(std::vector<std::vector<Piece>> &res);


    void showNextNStep2(std::vector<std::vector<Piece>> &res);

    void showInVirtualPiece(std::vector<std::vector<Piece>> &res, int index);

    void showXuanDianPiece(std::vector<std::vector<Piece>> &res);

private:



    void adjustColor(std::vector<std::vector<Piece>>& seqList);

    void adjustColor(std::vector<Piece>& seqList);

    //rotate 4 无旋转 5 TOPRIGHT 6 BOTTOMLEFT 7 BOTTOMRIGHT。不是真的旋转，只是记录一下是哪一种逆操作
    void AdjustPosToLeftDown(std::vector<Piece>& seq, int& rotate);

    //按左下对角线对称
    void symmetrization(std::vector<Piece>& seq);


    //逆操作将结果调回原位
    void adjustResultOrigin(std::vector<std::vector<Piece>>& res, int rotate);

    bool addnewBranchDS(std::shared_ptr<SGFTreeNode> node, std::vector<Piece> &seq, int index);

    bool addBranchDS(std::shared_ptr<SGFTreeNode> node, std::vector<Piece>& seq);

public:
    //TOSEE: 存的时候统一旋转位置放在左下，然后对称放两种。搜索的时候转化到左下就行了，结果再转化过去就行了
    //如何判断需要旋转，如果60%的棋子在左上右上右下，那么需要转换到左下，存的时候先正常存，再对称存一次
    bool addDSintoBook();

    void openAIMode(bool open);

    void openTryMode(bool open);
    void refresh();


    void startChooseMode();

    void closeChooseMode() {
        mMode = moldMode;
    }
    struct Region {
        int ownerColor;
        int liberties;
        std::vector<std::pair<int, int>> points;
    };


    int ownership[19][19];
    std::vector<Region> regions;

    void initializeBoard();

    void identifyRegions();

    void calculateOwnership();

    bool r();

    bool v();

    void completeBoard(std::vector<std::vector<Piece>> &board, std::vector<std::vector<Piece>> &newBoard);
    void c();


    void setCurrentPlayer(int color);

    void swapCurrentPlayer();

    int getCurrentPlayer() {
        return currentPlayer;
    }

    void ChangeShouShuState();

    std::shared_ptr<SGFTreeNode> getCurrentNode() {
        return historyNode;
    }
private:


    bool isOccupied(int row, int col);

    bool isOccupied(std::vector<std::vector<Piece>> &boarder, int row, int col);

    void closeVirtualStep();

    int hoverRow; // 当前鼠标所在行
    int hoverCol; // 当前鼠标所在列

    int currentPlayer; // 当前玩家（黑棋或白棋）
    QPixmap blackPiece; // 黑棋图片
    QPixmap whitePiece; // 白棋图片

    std::vector<std::vector<Piece>> zeroBoard;// x y
    //这两个可能有用，可以用当前节点，反向迭代回根节点获取历史和已下节点
    std::vector<Piece> pieceSeq;


    std::shared_ptr<SGFTreeNode> historyNode;

    //std::stack<std::vector<std::vector<Piece>>> history;  // 历史栈（用于撤销）
    //std::stack<std::vector<std::vector<Piece>>> undoStack;  // 重做栈（用于重做）
    //std::stack<std::vector<std::vector<Piece>>> redoStack;  // 重做栈（用于重做）
    int moveNumber;//当前手数
    int blackEaten;
    int whiteEaten;

    std::vector<std::pair<int, int>> blackLiberties;
    std::vector<std::pair<int, int>> whiteLiberties;
    std::vector<std::pair<int, int>> eatenNowList;
    float tiemu;//贴目
    SGFParser sgfParser;

    QTreeWidget* pieceTree;
    std::map<std::shared_ptr<SGFTreeNode>, QTreeWidgetItem*> treeItemMap;
    std::shared_ptr<SGFTreeNode> DingShiBook;
    std::map<std::string, std::string> DingShiSetupInfo;   
    std::string mDingShiBookPath;

signals:
    void playerChange(int currentPlayer);
    void getAIPiece(Piece piece, int color);
    void putOnePiece(Piece piece);
    void ChoosePieceNow(Piece piece);
public:
    std::shared_ptr<SGFTreeNode> root;
    std::vector<std::vector<Piece>> board;// x y
    std::map<std::string, std::string> setupInfo;//读取棋局获得的信息
    int allNumber;//总手数
    int mStepN;
    bool mTryMode;
    PutPieceType mPutPieceType;
    int mTryColor;
    std::vector<Piece> mTryModeSeq;
    std::stack<std::vector<std::vector<Piece>>> undoTryStack;  // 重做栈（用于重做）
    std::stack<std::vector<std::vector<Piece>>> redoTryStack;  // 重做栈（用于重做）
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
    QPixmap mVirBlackPiece; // 黑棋图片
    QPixmap mVirWhitePiece; // 白棋图片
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
};

#endif
