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

void SettingPage::loadSettings()
{
    QSettings settings("weiqi", "weiqi");
    QString defaultExe = "D:/download/katago-v1.15.3-eigen-windows-x64/katago.exe";
    QString defaultModel = "D:/download/katago-v1.15.3-eigen-windows-x64/kata1-b10c128-s41138688-d27396855.txt.gz";
    QString defaultConfig = "D:/download/katago-v1.15.3-eigen-windows-x64/default_gtp.cfg";
    ui->lineEdit_kataExe->setText(settings.value("kata/exePath", defaultExe).toString());
    ui->lineEdit_kataModel->setText(settings.value("kata/modelPath", defaultModel).toString());
    ui->lineEdit_kataConfig->setText(settings.value("kata/configPath", defaultConfig).toString());
}

void SettingPage::saveSettings()
{
    QSettings settings("weiqi", "weiqi");
    settings.setValue("kata/exePath", ui->lineEdit_kataExe->text());
    settings.setValue("kata/modelPath", ui->lineEdit_kataModel->text());
    settings.setValue("kata/configPath", ui->lineEdit_kataConfig->text());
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

