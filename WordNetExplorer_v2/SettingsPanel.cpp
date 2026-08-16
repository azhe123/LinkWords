#include "SettingsPanel.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFormLayout>

SettingsPanel::SettingsPanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f1535; border-radius: 16px; border: 1px solid #1a237e; margin: 20px;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(24);

    // 标题
    QLabel* icon = new QLabel("⚙️", this);
    icon->setStyleSheet("font-size: 48px; background: transparent; border: none;");
    icon->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(icon);

    QLabel* title = new QLabel("设置", this);
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #00d4ff; background: transparent; border: none;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);

    // API Key 设置区域
    QWidget* apiFrame = new QWidget(this);
    apiFrame->setStyleSheet("background: #0a0e27; border-radius: 12px; border: 1px solid #1a237e; padding: 20px;");
    QVBoxLayout* apiLayout = new QVBoxLayout(apiFrame);
    apiLayout->setSpacing(12);

    QLabel* apiTitle = new QLabel("🔐 AI API Key 设置", apiFrame);
    apiTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #fbbf24; background: transparent; border: none;");
    apiLayout->addWidget(apiTitle);

    QLabel* apiDesc = new QLabel("输入你的 API Key 以启用 AI 功能\n（输入内容将被隐藏，防止拍屏泄露）", apiFrame);
    apiDesc->setStyleSheet("font-size: 12px; color: #4a5568; background: transparent; border: none;");
    apiDesc->setAlignment(Qt::AlignCenter);
    apiLayout->addWidget(apiDesc);

    // 密码形式输入框
    m_apiKeyInput = new QLineEdit(apiFrame);
    m_apiKeyInput->setEchoMode(QLineEdit::Password);  // 密码模式，显示圆点
    m_apiKeyInput->setPlaceholderText("在此输入 API Key...");
    m_apiKeyInput->setStyleSheet(R"(
        QLineEdit {
            background: #1e293b;
            color: #00d4ff;
            border: 2px solid #334155;
            border-radius: 8px;
            padding: 12px;
            font-size: 14px;
        }
        QLineEdit:focus {
            border-color: #00d4ff;
        }
    )");
    apiLayout->addWidget(m_apiKeyInput);

    // 确认按钮
    m_confirmBtn = new QPushButton("确定并接入", apiFrame);
    m_confirmBtn->setStyleSheet(R"(
        QPushButton {
            background: #00d4ff;
            color: #0a0e27;
            border: none;
            border-radius: 8px;
            padding: 12px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background: #33ddff;
        }
        QPushButton:pressed {
            background: #00a8cc;
        }
    )");
    connect(m_confirmBtn, &QPushButton::clicked, this, &SettingsPanel::onConfirmClicked);
    apiLayout->addWidget(m_confirmBtn);

    // 状态提示
    QLabel* statusLabel = new QLabel("状态: 未接入", apiFrame);
    statusLabel->setStyleSheet("font-size: 12px; color: #64748b; background: transparent; border: none;");
    statusLabel->setAlignment(Qt::AlignCenter);
    apiLayout->addWidget(statusLabel);

    mainLayout->addWidget(apiFrame);

    // 预留接口说明
    QLabel* reserved = new QLabel("预留接口:\nsetApiKey(key)\ngetApiKey()\nvalidateApiKey()", this);
    reserved->setStyleSheet("font-size: 11px; color: #4a5568; background: transparent; border: none;");
    reserved->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(reserved);

    mainLayout->addStretch();
}

void SettingsPanel::onConfirmClicked()
{
    QString key = m_apiKeyInput->text().trimmed();
    if (!key.isEmpty()) {
        m_apiKey = key;
        emit apiKeySet(key);
        // TODO: 调用 validateApiKey() 验证并接入
    }
}

void SettingsPanel::setApiKey(const QString& key)
{
    m_apiKey = key;
    m_apiKeyInput->setText(key);
}

QString SettingsPanel::getApiKey() const
{
    return m_apiKey;
}

bool SettingsPanel::validateApiKey()
{
    // TODO: 后端实现 API Key 验证
    return !m_apiKey.isEmpty();
}
