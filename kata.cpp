#include "kata.h"
#include <QProcess>
#include <QDebug>
#include <QThread>
#include <QRegularExpression>
#include "piece.h"
#include "threadsafequeue.h"
#include <iostream>
Kata::Kata()
{
    mAnalyzeQueue = nullptr;
    mYinYanOutputQueue = new ThreadSafeQueue<QString>;
    mAnalyzeRunning = false;
    isYingYan = false;
}

Kata::~Kata()
{
    delete mYinYanOutputQueue;
}

Kata::Kata(std::vector<std::vector<Piece> > *board) : mBoard(board)
{
    mAnalyzeQueue = nullptr;
    mYinYanOutputQueue = new ThreadSafeQueue<QString>;
    mAnalyzeRunning = false;
    isYingYan = false;
}

void Kata::setPaths(const QString &exePath, const QString &modelPath, const QString &configPath)
{
    mExePath = exePath;
    mModelPath = modelPath;
    mConfigPath = configPath;
}

// 解析 showboard 输出并生成 19x19 的二维棋盘数组
void Kata::parseShowboard(const QString &showboardOutput, std::vector<std::vector<Piece>> &board) {
    // 去除无关信息，获取棋盘部分（假设每行棋盘信息为19个字符）
    QStringList lines = showboardOutput.split("\r\n", QString::SkipEmptyParts);
    int r = 0;
    while (r < lines.size()) {
        if (lines[r].startsWith("= MoveNum")) {
            break;
        }
        r++;
    }
    if (r == lines.size()) {
        return;
    }

    // 处理每一行棋盘
    for (int i = r + 2; i < BOARDWIDTH + r + 2; ++i) {
        QString line = lines[i];  // 反转行的顺序，从第19行开始处理
        int row = i - r - 2;
        int col = 0;
        for (int k = 0; k < line.size(); ++k) {
            if (col > 18) {
                qDebug() << "fatal error";
                return;
            }
            // 根据每行字符设置棋盘状态
            char s = line[k].toLatin1();
            if (s == 'X') {
                board[row][col].color = 0;
                board[row][col].row = row;
                board[row][col].col = col;
                col++;
            }
            else if (s == 'O') {
                board[row][col].color = 1;
                board[row][col].row = row;
                board[row][col].col = col;
                col++;
            }
            else if (s == '.') {
                board[row][col].color = 2;
                board[row][col].row = row;
                board[row][col].col = col;
                col++;
            }
        }
    }

    // 打印棋盘二维数组

    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            std::cout << board[i][j].color << " ";
        }
        std::cout << "\n";
    }
    fflush(stdout);
}

int Kata::startKata() {
    kataGoProcess = new QProcess(this);

    QString kataGoPath = mExePath;
    QString modelFilePath = mModelPath;
    QString configFilePath = mConfigPath;

    if (kataGoPath.isEmpty() || modelFilePath.isEmpty() || configFilePath.isEmpty()) {
        qDebug() << "KataGo paths not configured. Please set paths in Settings.";
        return -1;
    }

    QStringList arguments;
    arguments << "gtp"
              << "-model" << modelFilePath
              << "-config" << configFilePath;

    // 启动 KataGo 进程
    kataGoProcess->start(kataGoPath, arguments);

    // 检查是否成功启动
    if (!kataGoProcess->waitForStarted()) {
        qDebug() << "Failed to start KataGo! Error: " << kataGoProcess->errorString();
        return -1;
    }

    // 连接信号和槽来处理输出
    QObject::connect(kataGoProcess, &QProcess::readyReadStandardOutput, [this]() {
        QByteArray output = kataGoProcess->readAllStandardOutput();
        const QString str(output);
        mKatagoOutput += str;
        // 按行处理，避免 GTP 响应和 info move 混在同一个 chunk 中被丢弃
        QStringList lines = str.split(QRegExp("[\r\n]+"), QString::SkipEmptyParts);
        for (const QString& line : lines) {
            if (line.startsWith("info move") && !isYingYan) {
                if (mAnalyzeQueue != nullptr && mAnalyzeQueue->size() < 1000) {
                    mAnalyzeQueue->enqueue(line);
                    emit analyzeResultUpdate();
                }
            }
            else if (line.startsWith("info move") && isYingYan) {
                if (mYinYanOutputQueue->size() == 0) {
                    mYinYanOutputQueue->enqueue(line);
                }
            }
        }
        if (str.contains("X") && str.contains("O") && str.contains(".")) {
            parseShowboard(str, *mBoard);
        }
    });

    QObject::connect(kataGoProcess, &QProcess::readyReadStandardError, [this]() {
        QByteArray errorOutput = kataGoProcess->readAllStandardError();
        qDebug() << "KataGo Error Output: " << errorOutput;
    });
    return true;
}


void Kata::playOnePiece(Piece piece) {
    QString str("play ");
    str += piece.color == 0 ? "B " : "W ";
    str += showPiece(piece.row, piece.col);
    str += "\r\n";
    qDebug() << str;
    QByteArray arr;
    arr.append(str);
    kataGoProcess->write(arr);
    kataGoProcess->waitForFinished(200);

    if (mAnalyzeRunning && mAnalyzeQueue != nullptr) {
        kataGoProcess->waitForFinished(200);
        while (!mAnalyzeQueue->isEmpty()) {
            mAnalyzeQueue->dequeue(mAnalyzeOutput);
        }
        mAnalyzeOutput.clear();
        kataGoProcess->write("kata-analyze 100\n");
    }
}

void Kata::getAIPiece(Piece nowPiece, int color) {
    if (kataGoProcess == nullptr || kataGoProcess->state() == QProcess::NotRunning) {
        emit aiStatus("KataGo 未运行");
        emit getAIPieceSuccess(nullptr);
        return;
    }
    emit aiStatus("AI 思考中...");
    // 先告知 KataGo 对手下了哪步（直接写入，不用 sendCommand 以免污染输出缓冲区）
    QString playCmd = QString("play %1 %2\n")
                          .arg(nowPiece.color == 0 ? "B" : "W")
                          .arg(showPiece(nowPiece.row, nowPiece.col));
    kataGoProcess->write(playCmd.toLatin1());
    // 等待 play 命令的响应
    mKatagoOutput.clear();
    int cnt = 0;
    while (!mKatagoOutput.replace("\r\n", "\n").contains("\n\n") && cnt < 20) {
        kataGoProcess->waitForReadyRead(100);
        cnt++;
    }
    mKatagoOutput.clear();
    // 发送 genmove 命令
    QString genmoveCmd = (color == 0) ? "genmove black\n" : "genmove white\n";
    kataGoProcess->write(genmoveCmd.toLatin1());
    cnt = 0;
    while (!mKatagoOutput.replace("\r\n", "\n").contains("\n\n") && cnt < 300) {
        kataGoProcess->waitForReadyRead(100);
        cnt++;
    }
    qDebug() << "genmove raw output:" << mKatagoOutput;
    // 从输出中提取 GTP 响应：格式为 "= MOVE\r\n\r\n"
    QString response;
    QStringList lines = mKatagoOutput.split(QRegExp("[\r\n]+"), QString::SkipEmptyParts);
    for (const QString& line : lines) {
        QString trimmed = line.trimmed();
        if (trimmed.startsWith("=") && !trimmed.startsWith("info")) {
            QString moveStr = trimmed.mid(1).trimmed();
            if (!moveStr.isEmpty()) {
                response = moveStr;
                break;
            }
        }
    }
    qDebug() << "parsed response:" << response;
    if (!response.isEmpty() && response != "resign" && response != "pass") {
        Piece* newPiece = new Piece;
        newPiece->load(response);
        newPiece->color = color;
        if (isValid(*newPiece)) {
            emit aiStatus(QString("AI 落子: %1").arg(showPiece(*newPiece)));
            emit getAIPieceSuccess(newPiece);
        } else {
            delete newPiece;
            emit aiStatus(QString("AI 返回无效着法: %1").arg(response));
            emit getAIPieceSuccess(nullptr);
        }
    } else if (response == "pass") {
        emit aiStatus("AI 选择 pass");
        emit getAIPieceSuccess(nullptr);
    } else if (response == "resign") {
        emit aiStatus("AI 认输");
        emit getAIPieceSuccess(nullptr);
    } else {
        emit aiStatus(QString("AI 响应超时 (输出: %1)").arg(mKatagoOutput.left(50)));
        emit getAIPieceSuccess(nullptr);
    }
}

bool Kata::isValid(Piece piece) {
    if (piece.row >= 0 && piece.row <= 18 && piece.col >= 0 && piece.col <= 18 && piece.color <= 2 && piece.color >= 0) {
        return true;
    }
    return false;
}


std::vector<Piece> Kata::getMoveHistory(std::shared_ptr<SGFTreeNode> node) {
    std::vector<Piece> pieceList;
    auto p = node;
    while (p != nullptr && p->move.color != -1) {
        if (isValid(p->move)) {
            pieceList.push_back(p->move);
            p = p->parent.lock();
        }
        else {
            qDebug() << "Fatal Error" << showPiece(p->move);
        }
    }
    std::reverse(pieceList.begin(), pieceList.end());
    return pieceList;
}

QList<MoveAnalysis> Kata::analyzeFullGame(std::shared_ptr<SGFTreeNode> gameRoot) {

    // 重置棋盘并设置规则
    sendCommand("clear_board");
    sendCommand("boardsize 19");
    sendCommand("kata-set-rules chinese");
    analysisList.clear();
    // 遍历棋局历史
    std::vector<Piece> moveHistory = getMoveHistory(gameRoot); // 实现获取历史着法
    isYingYan = true;
    for (int i = 0; i < (int)moveHistory.size(); ++i) {
        mYinYanOutputQueue->clear();
        // 发送分析请求，获取当前局面的所有候选着法
        sendCommand("kata-analyze 100 maxmoves 10"); // 分析前20个候选着法
        int cnt = 0;
        while (mYinYanOutputQueue->size() == 0 && cnt < 100) {
            kataGoProcess->waitForReadyRead(30);
            cnt++;
        }
        QString yinyanStr;
        sendCommand("");
        // 累积队列中的所有行（信号处理器按行入队）
        while (mYinYanOutputQueue->size() != 0) {
            QString line;
            mYinYanOutputQueue->dequeue(line);
            yinyanStr += " " + line;
        }
        if (yinyanStr.isEmpty()) {
            qDebug() << i <<" ERRRRRRRRRRRRRRRRRRRRRRRRRRRRRR";
            break;
        }
        auto move = moveHistory[i];
        // 播放到当前局面
        QString cmd = QString("play %1 %2\n")
                          .arg(move.color == 0 ? "B" : "W")
                          .arg(move.toString());
        qDebug() << "seq " << i << " " << cmd;
        sendCommand(cmd);
        kataGoProcess->waitForFinished(30);
        MoveAnalysis analysis = parseAnalysisOutput(yinyanStr, move.toString());
        analysis.color = move.color;
        analysis.moveNumber = i + 1;
        analysisList.append(analysis);
    }

    //针对最后局面，分析一下形式
    mYinYanOutputQueue->clear();
    // 发送分析请求，获取当前局面的所有候选着法
    sendCommand("kata-analyze 100 maxmoves 10"); // 分析前20个候选着法
    int cnt = 0;
    while (mYinYanOutputQueue->size() == 0 && cnt < 100) {
        kataGoProcess->waitForReadyRead(30);
        cnt++;
    }
    QString yinyanStr;
    sendCommand("");
    while (mYinYanOutputQueue->size() != 0) {
        QString line;
        mYinYanOutputQueue->dequeue(line);
        yinyanStr += " " + line;
    }
    if (yinyanStr.isEmpty()) {
        qDebug() << "last" <<" ERRRRRRRRRRRRRRRRRRRRRRRRRRRRRR";
    }
    MoveAnalysis analysis = parseAnalysisOutput(yinyanStr, "");
    analysis.moveNumber = moveHistory.size() + 1;
    analysis.color = !moveHistory[moveHistory.size() - 1].color;
    analysisList.append(analysis);
    if (analysisList.size() != (int)moveHistory.size() + 1) {
        qDebug() << "YYYYYYYYYYYYYYYYYYYYYYYYYYYYY";
        return {};
    }
    return analysisList;
}


MoveAnalysis Kata::parseAnalysisOutput(const QString& output, const QString& userMove) {
    MoveAnalysis analysis;
    analysis.winRate = -1;
    analysis.scoreLead = 0;
    analysis.aiRank = -1;
    analysis.isUserMoveBest = false;

    QStringList lines = output.split("info ");
    QList<QPair<double, QString>> moves; // 保存（胜率, 着法）

    bool flag = false;
    for (const QString& line : lines) {
        if (line.size() != 0) {
            QRegularExpression regex(
                "move (\\w+) .* winrate ([0-9.]+) scoreMean ([+-]?[0-9.]+)");
            QRegularExpressionMatch match = regex.match(line);
            if (match.hasMatch()) {
                QString move = match.captured(1);
                double winRate = match.captured(2).toDouble();
                double scoreLead = match.captured(3).toDouble();
                if (flag == false) {
                    //一选胜率作为当前胜率（是还没下当前手的胜率）。
                    analysis.winRate = winRate;
                    analysis.scoreLead = scoreLead;
                    flag = true;
                }
                qDebug() << "{}{} "<< move << " " << winRate << " " << scoreLead;
                // 记录所有候选着法
                moves.append(qMakePair(winRate, move));
            }
        }
    }

    // 按胜率排序，确定AI推荐排名
    std::sort(moves.begin(), moves.end(), [](auto& a, auto& b) {
        return a.first > b.first; // 降序排列
    });

    if (userMove != "") {
        // 记录排名和推荐着法
        for (int i = 0; i < moves.size(); ++i) {
            if (moves[i].second == userMove) {
                analysis.aiRank = i;
                analysis.isUserMoveBest = (i == 0);
            }
            analysis.topMoves.append(moves[i].second);
        }
    }
    else {
        for (int i = 0; i < moves.size(); ++i) {
            analysis.topMoves.append(moves[i].second);
        }
        //最后一手用户没有落子
    }

    return analysis;
}

void Kata::sendCommand(const QString &cmd)
{
    kataGoProcess->write(cmd.toLatin1() + "\n");
    kataGoProcess->waitForFinished(10);
}

void Kata::reInitKata(std::shared_ptr<SGFTreeNode> head)
{
    if (head == nullptr) {
        return;
    }
    root = head;
    auto p = head;
    while (p != nullptr) {
        Piece piece = p->move;
        QString str("play ");
        str += piece.color == 0 ? "B " : "W ";
        str += showPiece(piece.row, piece.col);
        str += "\r\n";
        qDebug() << str;
        QByteArray arr;
        arr.append(str);
        kataGoProcess->write(arr);
        kataGoProcess->waitForFinished(100);
        if (p->branches.size() > 0) {
            p = p->branches[0];
        }
        else {
            break;
        }
    }
}

void Kata::setupBoard(std::shared_ptr<SGFTreeNode> node)
{
    kataGoProcess->write("kgs-rules chinese\n");
    kataGoProcess->waitForFinished(10);
    kataGoProcess->write("komi 7.5\n");
    kataGoProcess->waitForFinished(10);
    kataGoProcess->write("clear_board\n");
    kataGoProcess->waitForFinished(10);
    kataGoProcess->write("boardsize 19\n");
    kataGoProcess->waitForFinished(10);
    std::vector<Piece> pieceList;
    auto p = node;
    while (p != nullptr && p->move.color != -1) {
        if (isValid(p->move)) {
            pieceList.push_back(p->move);
            p = p->parent.lock();
        }
        else {
            qDebug() << "Fatal Error" << showPiece(p->move);
        }
    }
    std::reverse(pieceList.begin(), pieceList.end());
    for (auto piece : pieceList) {
        QString str = QString("play ") + (piece.color == 0 ? "B " : "W ") + showPiece(piece.row, piece.col) + "\n";
        kataGoProcess->write(str.toLatin1());
        kataGoProcess->waitForFinished(10);
    }
    kataGoProcess->waitForFinished(100);
}

void Kata::calculateScore(std::shared_ptr<SGFTreeNode> node, JudgeInfo *info)
{
    if (kataGoProcess == nullptr || kataGoProcess->state() == QProcess::NotRunning) {
        emit aiStatus("KataGo 未运行");
        return;
    }
    emit aiStatus("形势判断中...");
    info->reset();
    setupBoard(node);
    mKatagoOutput.clear();
    sendCommand("kata-raw-nn 0");
    int cnt = 0;
    while (!mKatagoOutput.replace("\r\n", "\n").contains("\n\n") && cnt < 200) {
        kataGoProcess->waitForReadyRead(100);
        cnt++;
    }
    if (mKatagoOutput.isEmpty()) {
        emit aiStatus("形势判断超时");
        return;
    }
    if (!mKatagoOutput.startsWith("= symmetry")) {
        emit aiStatus("形势判断失败：KataGo 返回异常");
        return;
    }
    bool ret = info->parse(mKatagoOutput);
    if (ret) {
        emit aiStatus(QString("形势判断完成：白棋胜率 %1%，领先 %2 目")
                          .arg(info->whiteWin * 100, 0, 'f', 1)
                          .arg(info->whiteLead, 0, 'f', 1));
        emit calculateScoreSuccess();
    } else {
        emit aiStatus("形势判断失败：解析结果出错");
    }
}

void Kata::calculateEndScore(std::shared_ptr<SGFTreeNode> node, JudgeInfo *info)
{
    if (kataGoProcess == nullptr || kataGoProcess->state() == QProcess::NotRunning) {
        emit aiStatus("KataGo 未运行");
        return;
    }
    emit aiStatus("智能裁判计算中...");
    info->reset();
    setupBoard(node);
    mKatagoOutput.clear();
    sendCommand("final_score");
    int cnt = 0;
    while (!mKatagoOutput.replace("\r\n", "\n").contains("\n\n") && cnt < 200) {
        kataGoProcess->waitForReadyRead(100);
        cnt++;
    }
    if (mKatagoOutput.isEmpty()) {
        emit aiStatus("智能裁判超时");
        return;
    }
    bool ret = info->parseEnd(mKatagoOutput);
    if (ret) {
        QString result = (info->judgeWhiteWin > 0)
                             ? QString("白胜 %1 目").arg(info->judgeWhiteWin, 0, 'f', 1)
                             : QString("黑胜 %1 目").arg(-info->judgeWhiteWin, 0, 'f', 1);
        emit aiStatus(QString("智能裁判结果：%1").arg(result));
        emit calculateEndResultSuccess();
    } else {
        emit aiStatus(QString("智能裁判结果：%1").arg(mKatagoOutput.trimmed()));
    }
}

void Kata::startKataAnalyze(std::shared_ptr<SGFTreeNode> node, ThreadSafeQueue<QString> *queue)
{
    //judgeBlackWin
    //根据棋局规则，选择katago规则
//    kataGoProcess->write("komi 7.5\n");
//    kataGoProcess->waitForFinished(10);
    kataGoProcess->write("clear_board\n");
    kataGoProcess->waitForFinished(10);
    kataGoProcess->write("boardsize 19\n");
    kataGoProcess->waitForFinished(10);
    kataGoProcess->write("kata-set-rules chinese\n");
    kataGoProcess->waitForFinished(10);
    std::vector<Piece> pieceList;
    auto p = node;
    while (p != nullptr && p->move.color != -1) {
        if (isValid(p->move)) {
            pieceList.push_back(p->move);
            p = p->parent.lock();
        }
        else {
            qDebug() << "Fatal Error1" << showPiece(p->move);
        }
    }
    std::reverse(pieceList.begin(), pieceList.end());
    for (auto piece : pieceList) {
        QString str;
        str = QString("play ") + (piece.color == 0 ? "B " : "W ") + showPiece(piece.row, piece.col) + "\n";
        //qDebug() << str;
        kataGoProcess->write(str.toLatin1());
        kataGoProcess->waitForFinished(10);
    }
    mAnalyzeQueue = queue;
    mAnalyzeRunning = true;


    kataGoProcess->waitForFinished(200);
    mAnalyzeQueue->clear();
    mAnalyzeOutput.clear();
    kataGoProcess->write("kata-analyze 100\n");
}

void Kata::stopKataAnalyze()
{
    kataGoProcess->write("\n");
    mAnalyzeRunning = false;
    kataGoProcess->waitForFinished(300);
    mAnalyzeOutput.clear();
    if (mAnalyzeQueue != nullptr) {
        mAnalyzeQueue->clear();
    }
}




//suicide: (true | false)- 多子自杀是否合法。
//ko: ("SIMPLE" | "POSITIONAL" | "SITUATIONAL")- 用于防止循环的规则。
//whiteHandicapBonus\":\"0
//whiteHandicapBonus ("0" | "N-1" | "N")- 在让分盘游戏中，无论白方获得 0、N-1 还是 N 奖励分，其中 N 是黑方让分石的数量。


int Kata::test() {
    if (kataGoProcess == nullptr || kataGoProcess->state() == QProcess::NotRunning) {
        emit aiStatus("KataGo 未运行");
        return -1;
    }
    emit aiStatus("正在同步棋盘到 KataGo...");
    sendCommand("clear_board");
    sendCommand("boardsize 19");
    // 遍历当前棋盘，把已有棋子发给 KataGo
    if (mBoard != nullptr) {
        for (int i = 0; i < BOARDWIDTH; i++) {
            for (int j = 0; j < BOARDWIDTH; j++) {
                if ((*mBoard)[i][j].color == 0 || (*mBoard)[i][j].color == 1) {
                    QString cmd = QString("play %1 %2")
                                      .arg((*mBoard)[i][j].color == 0 ? "B" : "W")
                                      .arg(showPiece(i, j));
                    sendCommand(cmd);
                }
            }
        }
    }
    sendCommand("showboard");
    emit aiStatus("棋盘已同步到 KataGo");
    return 0;
}
