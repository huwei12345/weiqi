#include <QtTest/QtTest>
#include <QSettings>
#include "../settingpage.h"

class TestSettingPage : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void testDefaultPaths();
    void testSaveAndLoad();

private:
    SettingPage *page;
};

void TestSettingPage::initTestCase()
{
    // 清理测试用的 QSettings
    QSettings settings("weiqi", "weiqi");
    settings.remove("kata");
    page = new SettingPage;
}

void TestSettingPage::cleanupTestCase()
{
    delete page;
    QSettings settings("weiqi", "weiqi");
    settings.remove("kata");
}

void TestSettingPage::testDefaultPaths()
{
    // 未配置时应返回空字符串
    QCOMPARE(page->kataExePath(), QString(""));
    QCOMPARE(page->kataModelPath(), QString(""));
    QCOMPARE(page->kataConfigPath(), QString(""));
}

void TestSettingPage::testSaveAndLoad()
{
    // 写入配置
    QSettings settings("weiqi", "weiqi");
    settings.setValue("kata/exePath", "C:/katago/katago.exe");
    settings.setValue("kata/modelPath", "C:/katago/model.txt.gz");
    settings.setValue("kata/configPath", "C:/katago/config.cfg");

    // 创建新的 SettingPage 实例模拟重新加载
    SettingPage newPage;
    QCOMPARE(newPage.kataExePath(), QString("C:/katago/katago.exe"));
    QCOMPARE(newPage.kataModelPath(), QString("C:/katago/model.txt.gz"));
    QCOMPARE(newPage.kataConfigPath(), QString("C:/katago/config.cfg"));
}

QTEST_MAIN(TestSettingPage)
#include "test_settingpage.moc"
