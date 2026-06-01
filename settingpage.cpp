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
    ui->lineEdit_kataExe->text();
    ui->lineEdit_kataExe->setText(settings.value("kata/exePath", "").toString());
    ui->lineEdit_kataModel->setText(settings.value("kata/modelPath", "").toString());
    ui->lineEdit_kataConfig->setText(settings.value("kata/configPath", "").toString());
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

