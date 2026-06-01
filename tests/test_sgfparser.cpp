#include <QtTest/QtTest>
#include <map>
#include "../sgfparser.h"

class TestSGFParser : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void testParseSimpleLinear();
    void testParseBranching();
    void testParseBranchingMoveCount();
    void testSaveAndReload();

private:
    SGFParser parser;
};

void TestSGFParser::initTestCase()
{
}

void TestSGFParser::testParseSimpleLinear()
{
    // 简单线性棋谱：B[pd] W[dp] B[pp]
    std::string sgf = "(;GM[1]SZ[19];B[pd];W[dp];B[pp])";
    std::map<std::string, std::string> setupInfo;
    auto root = parser.parseSGF(sgf, setupInfo);

    QVERIFY(root != nullptr);
    // root 本身是虚拟节点，第一个子节点是 B[pd]
    QCOMPARE(root->branches.size(), (size_t)1);
    auto first = root->branches[0];
    QCOMPARE(first->move.color, (int)Color::Black);
    QCOMPARE(first->move.col, 15); // 'p' - 'a'
    QCOMPARE(first->move.row, 3);  // 'd' - 'a'

    // W[dp]
    QCOMPARE(first->branches.size(), (size_t)1);
    auto second = first->branches[0];
    QCOMPARE(second->move.color, (int)Color::White);
    QCOMPARE(second->move.col, 3);  // 'd' - 'a'
    QCOMPARE(second->move.row, 15); // 'p' - 'a'

    // B[pp]
    QCOMPARE(second->branches.size(), (size_t)1);
    auto third = second->branches[0];
    QCOMPARE(third->move.color, (int)Color::Black);
    QCOMPARE(third->move.col, 15); // 'p' - 'a'
    QCOMPARE(third->move.row, 15); // 'p' - 'a'

    // 无更多分支
    QCOMPARE(third->branches.size(), (size_t)0);
}

void TestSGFParser::testParseBranching()
{
    // 分支棋谱：主线 B[pd] W[dp]，然后分支 W[dd] 或 W[pp]
    std::string sgf = "(;GM[1]SZ[19];B[pd];W[dp](;W[dd])(;W[pp]))";
    std::map<std::string, std::string> setupInfo;
    auto root = parser.parseSGF(sgf, setupInfo);

    QVERIFY(root != nullptr);
    auto first = root->branches[0]; // B[pd]
    auto second = first->branches[0]; // W[dp]

    // W[dp] 之后应该有两个分支
    QCOMPARE(second->branches.size(), (size_t)2);

    auto branch1 = second->branches[0];
    auto branch2 = second->branches[1];

    QCOMPARE(branch1->move.color, (int)Color::White);
    QCOMPARE(branch1->move.col, 3);  // 'd' - 'a'
    QCOMPARE(branch1->move.row, 3);  // 'd' - 'a'

    QCOMPARE(branch2->move.color, (int)Color::White);
    QCOMPARE(branch2->move.col, 15); // 'p' - 'a'
    QCOMPARE(branch2->move.row, 15); // 'p' - 'a'
}

void TestSGFParser::testParseBranchingMoveCount()
{
    // 测试分支中多步棋
    std::string sgf = "(;GM[1]SZ[19];B[pd];W[dp](;W[dd];B[pj])(;W[pp];B[dp]))";
    std::map<std::string, std::string> setupInfo;
    auto root = parser.parseSGF(sgf, setupInfo);

    auto first = root->branches[0]; // B[pd]
    auto second = first->branches[0]; // W[dp]

    QCOMPARE(second->branches.size(), (size_t)2);

    auto branch1 = second->branches[0]; // W[dd]
    QCOMPARE(branch1->branches.size(), (size_t)1);
    QCOMPARE(branch1->branches[0]->move.color, (int)Color::Black); // B[pj]

    auto branch2 = second->branches[1]; // W[pp]
    QCOMPARE(branch2->branches.size(), (size_t)1);
    QCOMPARE(branch2->branches[0]->move.color, (int)Color::Black); // B[dp]
}

void TestSGFParser::testSaveAndReload()
{
    // 保存后重新加载应保持一致
    std::string sgf = "(;GM[1]SZ[19];B[pd];W[dp];B[pp])";
    std::map<std::string, std::string> setupInfo;
    auto root = parser.parseSGF(sgf, setupInfo);

    // 保存到临时文件
    std::string tmpFile = "test_save.sgf";
    parser.saveSGF(tmpFile, root, setupInfo);

    // 重新加载
    std::map<std::string, std::string> setupInfo2;
    auto root2 = parser.parse(tmpFile, setupInfo2);

    QVERIFY(root2 != nullptr);
    QCOMPARE(root2->branches.size(), (size_t)1);
    QCOMPARE(root2->branches[0]->move.col, 15);
    QCOMPARE(root2->branches[0]->move.row, 3);

    // 清理
    std::remove(tmpFile.c_str());
}

QTEST_MAIN(TestSGFParser)
#include "test_sgfparser.moc"
