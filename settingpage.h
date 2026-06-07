#ifndef SETTINGPAGE_H
#define SETTINGPAGE_H

#include <QWidget>
#include <QSettings>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QDir>

namespace Ui {
class SettingPage;
}

class SettingPage : public QWidget
{
    Q_OBJECT

public:
    explicit SettingPage(QWidget *parent = nullptr);
    ~SettingPage();

    QString kataExePath() const;
    QString kataModelPath() const;
    QString kataConfigPath() const;

private slots:
    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

private:
    void loadSettings();
    void saveSettings();

    Ui::SettingPage *ui;
};

#endif // SETTINGPAGE_H
