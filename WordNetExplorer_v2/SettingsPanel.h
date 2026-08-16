#ifndef SETTINGSPANEL_H
#define SETTINGSPANEL_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

// ============================================
// 设置面板 - API Key 输入（密码形式）
// ============================================

class SettingsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPanel(QWidget* parent = nullptr);

    // 预留接口
    void setApiKey(const QString& key);
    QString getApiKey() const;
    bool validateApiKey();  // 验证并接入API

signals:
    void apiKeySet(const QString& key);  // API Key 设置完成

private slots:
    void onConfirmClicked();

private:
    QLineEdit* m_apiKeyInput;   // 密码形式输入
    QPushButton* m_confirmBtn;
    QString m_apiKey;
};

#endif // SETTINGSPANEL_H
