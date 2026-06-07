#include "settingpage.h"
#include "ui_settingpage.h"

SettingPage::SettingPage(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::SettingPage)
{
    ui->setupUi(this);
    loadSettings();
}

SettingPage::~SettingPage()
{
    delete ui;
}

QString SettingPage::kataExePath() const
{
    return ui->lineEdit_kataExe->text();
}

QString SettingPage::kataModelPath() const
{
    return ui->lineEdit_kataModel->text();
}

QString SettingPage::kataConfigPath() const
{
    return ui->lineEdit_kataConfig->text();
}

static QString configFilePath()
{
    // 优先使用程序同目录下的 config.json
    QString appDir = QCoreApplication::applicationDirPath();
    QString localConfig = appDir + "/config.json";
    if (QFile::exists(localConfig)) {
        return localConfig;
    }
    // 回退到源码目录
    return "G:/weiqi/config.json";
}

void SettingPage::loadSettings()
{
    QString path = configFilePath();
    QFile file(path);
    if (file.open(QIODevice::ReadOnly)) {
        QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
        file.close();
        QJsonObject root = doc.object();
        QJsonObject kata = root["katago"].toObject();
        ui->lineEdit_kataExe->setText(kata["exePath"].toString());
        ui->lineEdit_kataModel->setText(kata["modelPath"].toString());
        ui->lineEdit_kataConfig->setText(kata["configPath"].toString());
    } else {
        // 配置文件不存在，使用默认值
        ui->lineEdit_kataExe->setText("D:/download/katago-v1.15.3-opencl-windows-x64/katago.exe");
        ui->lineEdit_kataModel->setText("D:/download/katago-v1.15.3-opencl-windows-x64/kata1-b10c128-s41138688-d27396855.txt.gz");
        ui->lineEdit_kataConfig->setText("D:/download/katago-v1.15.3-opencl-windows-x64/default_gtp.cfg");
    }
}

void SettingPage::saveSettings()
{
    QJsonObject kata;
    kata["exePath"] = ui->lineEdit_kataExe->text();
    kata["modelPath"] = ui->lineEdit_kataModel->text();
    kata["configPath"] = ui->lineEdit_kataConfig->text();

    QJsonObject root;
    root["katago"] = kata;

    QString path = configFilePath();
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(root).toJson());
        file.close();
    }
}

void SettingPage::on_buttonBox_accepted()
{
    saveSettings();
    hide();
}


void SettingPage::on_buttonBox_rejected()
{
    loadSettings();
    hide();
}
