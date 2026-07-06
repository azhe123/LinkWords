#include "SettingsPanel.h"
#include "AIEngine.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QPushButton>
#include <QEvent>

SettingsPanel::SettingsPanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignTop);
    mainLayout->setContentsMargins(40, 30, 40, 30);
    mainLayout->setSpacing(12);

    // 标题
    QLabel* title = new QLabel("设置", this);
    title->setStyleSheet("font-size: 24px; font-weight: bold; color: #00d4ff; border: none;");
    title->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(title);
    mainLayout->addSpacing(12);

    // ============================================================
    // API key 设置 — 可折叠横条
    // ============================================================
    QFrame* apiSection = new QFrame(this);
    apiSection->setObjectName("apiSection");
    apiSection->setStyleSheet(R"(
        QFrame#apiSection {
            background: #1e293b; border-radius: 8px; border: 1px solid #334155;
        }
    )");
    apiSection->setFixedWidth(520);

    QVBoxLayout* apiOuter = new QVBoxLayout(apiSection);
    apiOuter->setSpacing(0);
    apiOuter->setContentsMargins(0, 0, 0, 0);

    // ----- 横条标题（QFrame + eventFilter，不用 QPushButton）-----
    m_apiHeader = new QFrame(apiSection);
    m_apiHeader->setObjectName("apiHeader");
    m_apiHeader->setCursor(Qt::PointingHandCursor);
    m_apiHeader->setStyleSheet(R"(
        QFrame#apiHeader {
            background: transparent; border: none; border-radius: 8px;
        }
        QFrame#apiHeader:hover { background: rgba(255, 255, 255, 0.05); }
    )");
    m_apiHeader->installEventFilter(this);

    QHBoxLayout* apiHdrLayout = new QHBoxLayout(m_apiHeader);
    apiHdrLayout->setContentsMargins(16, 14, 16, 14);

    m_apiArrow = new QLabel("▶", m_apiHeader);
    m_apiArrow->setStyleSheet("font-size: 10px; color: #64748b; border: none; background: transparent;");
    apiHdrLayout->addWidget(m_apiArrow);
    apiHdrLayout->addSpacing(8);

    QLabel* apiTitle = new QLabel("API key 设置", m_apiHeader);
    apiTitle->setStyleSheet("font-size: 15px; font-weight: bold; color: #fbbf24; border: none; background: transparent;");
    apiHdrLayout->addWidget(apiTitle);
    apiHdrLayout->addStretch();

    QString savedKey = AIEngine::instance().loadApiKey();
    QLabel* apiStatusHint = new QLabel(savedKey.isEmpty() ? "未接入" : "已配置", m_apiHeader);
    apiStatusHint->setObjectName("apiStatusHint");
    QString statusColor = savedKey.isEmpty() ? "#64748b" : "#34d399";
    apiStatusHint->setStyleSheet(QString("font-size: 12px; color: %1; border: none; background: transparent;").arg(statusColor));
    apiHdrLayout->addWidget(apiStatusHint);

    apiOuter->addWidget(m_apiHeader);

    // ----- 可折叠内容 -----
    m_apiContent = new QWidget(apiSection);
    m_apiContent->setObjectName("apiContent");
    m_apiContent->setStyleSheet("background: transparent;");

    QVBoxLayout* apiContentLayout = new QVBoxLayout(m_apiContent);
    apiContentLayout->setContentsMargins(16, 0, 16, 16);
    apiContentLayout->setSpacing(10);

    // 分隔线
    QFrame* sep1 = new QFrame(m_apiContent);
    sep1->setFrameShape(QFrame::HLine);
    sep1->setStyleSheet("border: none; border-top: 1px solid #334155; background: transparent; max-height: 1px;");
    apiContentLayout->addWidget(sep1);

    // 说明文字
    QLabel* apiDesc = new QLabel("输入 DeepSeek API Key 以启用 AI 例句生成功能", m_apiContent);
    apiDesc->setStyleSheet("font-size: 12px; color: #94a3b8; background: transparent; border: none;");
    apiDesc->setWordWrap(true);
    apiContentLayout->addWidget(apiDesc);

    // 输入框
    m_apiKeyInput = new QLineEdit(m_apiContent);
    m_apiKeyInput->setEchoMode(QLineEdit::Password);
    m_apiKeyInput->setPlaceholderText("在此输入 API Key...");
    m_apiKeyInput->setStyleSheet(R"(
        QLineEdit {
            background: #0f172a; color: #00d4ff;
            border: 2px solid #334155; border-radius: 8px;
            padding: 12px; font-size: 14px;
        }
        QLineEdit:focus { border-color: #00d4ff; }
    )");
    apiContentLayout->addWidget(m_apiKeyInput);

    // 按钮行
    QHBoxLayout* btnRow = new QHBoxLayout();
    btnRow->setSpacing(12);

    m_confirmBtn = new QPushButton("保存并验证", m_apiContent);
    m_confirmBtn->setStyleSheet(R"(
        QPushButton {
            background: #00d4ff; color: #0f172a; border: none;
            border-radius: 8px; padding: 10px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #33ddff; }
    )");
    connect(m_confirmBtn, &QPushButton::clicked, this, &SettingsPanel::onConfirmClicked);
    btnRow->addWidget(m_confirmBtn);

    m_clearBtn = new QPushButton("清空 API", m_apiContent);
    m_clearBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent; color: #f87171;
            border: 1px solid #f87171; border-radius: 8px;
            padding: 10px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #f87171; color: #0f172a; }
    )");
    connect(m_clearBtn, &QPushButton::clicked, this, &SettingsPanel::onClearApi);
    btnRow->addWidget(m_clearBtn);

    apiContentLayout->addLayout(btnRow);

    // 状态标签
    m_statusLabel = new QLabel(savedKey.isEmpty() ? "状态: 未接入" : "状态: 已保存密钥", m_apiContent);
    QString slColor = savedKey.isEmpty() ? "#64748b" : "#34d399";
    m_statusLabel->setStyleSheet(QString("font-size: 12px; color: %1; background: transparent; border: none;").arg(slColor));
    m_statusLabel->setAlignment(Qt::AlignCenter);
    apiContentLayout->addWidget(m_statusLabel);

    if (!savedKey.isEmpty()) {
        m_apiKeyInput->setText(savedKey);
        m_apiKey = savedKey;
    }

    m_apiContent->setVisible(false);
    apiOuter->addWidget(m_apiContent);

    mainLayout->addWidget(apiSection, 0, Qt::AlignHCenter);

    // ============================================================
    // 说明 — 可折叠横条
    // ============================================================
    QFrame* infoSection = new QFrame(this);
    infoSection->setObjectName("infoSection");
    infoSection->setStyleSheet(R"(
        QFrame#infoSection {
            background: #1e293b; border-radius: 8px; border: 1px solid #334155;
        }
    )");
    infoSection->setFixedWidth(520);

    QVBoxLayout* infoOuter = new QVBoxLayout(infoSection);
    infoOuter->setSpacing(0);
    infoOuter->setContentsMargins(0, 0, 0, 0);

    // ----- 横条标题（QFrame + eventFilter）-----
    m_infoHeader = new QFrame(infoSection);
    m_infoHeader->setObjectName("infoHeader");
    m_infoHeader->setCursor(Qt::PointingHandCursor);
    m_infoHeader->setStyleSheet(R"(
        QFrame#infoHeader {
            background: transparent; border: none; border-radius: 8px;
        }
        QFrame#infoHeader:hover { background: rgba(255, 255, 255, 0.05); }
    )");
    m_infoHeader->installEventFilter(this);

    QHBoxLayout* infoHdrLayout = new QHBoxLayout(m_infoHeader);
    infoHdrLayout->setContentsMargins(16, 14, 16, 14);

    m_infoArrow = new QLabel("▶", m_infoHeader);
    m_infoArrow->setStyleSheet("font-size: 10px; color: #64748b; border: none; background: transparent;");
    infoHdrLayout->addWidget(m_infoArrow);
    infoHdrLayout->addSpacing(8);

    QLabel* infoTitle = new QLabel("说明", m_infoHeader);
    infoTitle->setStyleSheet("font-size: 15px; font-weight: bold; color: #38bdf8; border: none; background: transparent;");
    infoHdrLayout->addWidget(infoTitle);
    infoHdrLayout->addStretch();

    infoOuter->addWidget(m_infoHeader);

    // ----- 可折叠内容 -----
    m_infoContent = new QWidget(infoSection);
    m_infoContent->setObjectName("infoContent");
    m_infoContent->setStyleSheet("background: transparent;");

    QVBoxLayout* infoContentLayout = new QVBoxLayout(m_infoContent);
    infoContentLayout->setContentsMargins(16, 0, 16, 16);
    infoContentLayout->setSpacing(10);

    QFrame* sep2 = new QFrame(m_infoContent);
    sep2->setFrameShape(QFrame::HLine);
    sep2->setStyleSheet("border: none; border-top: 1px solid #334155; background: transparent; max-height: 1px;");
    infoContentLayout->addWidget(sep2);

    QLabel* infoLabel = new QLabel(
        "WordNet 词库已加载\n"
        "支持近义词、反义词、形近词查询\n"
        "支持语义距离计算和关联词图谱",
        m_infoContent
    );
    infoLabel->setStyleSheet("font-size: 12px; color: #94a3b8; background: transparent; border: none; line-height: 1.6;");
    infoLabel->setAlignment(Qt::AlignCenter);
    infoContentLayout->addWidget(infoLabel);

    m_infoContent->setVisible(false);
    infoOuter->addWidget(m_infoContent);

    mainLayout->addWidget(infoSection, 0, Qt::AlignHCenter);

    mainLayout->addStretch();
}

// ============================================================
// 事件过滤器 — 捕获横条点击
// ============================================================
bool SettingsPanel::eventFilter(QObject* obj, QEvent* event)
{
    if (event->type() == QEvent::MouseButtonPress) {
        if (obj == m_apiHeader) {
            toggleApiSection();
            return true;
        }
        if (obj == m_infoHeader) {
            toggleInfoSection();
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}

// ============================================================
// 插槽
// ============================================================

void SettingsPanel::toggleApiSection()
{
    bool expanded = m_apiContent->isVisible();
    m_apiContent->setVisible(!expanded);
    m_apiArrow->setText(expanded ? "▶" : "▼");
}

void SettingsPanel::toggleInfoSection()
{
    bool expanded = m_infoContent->isVisible();
    m_infoContent->setVisible(!expanded);
    m_infoArrow->setText(expanded ? "▶" : "▼");
}

void SettingsPanel::onConfirmClicked()
{
    QString key = m_apiKeyInput->text().trimmed();
    if (!key.isEmpty()) {
        m_apiKey = key;
        AIEngine::instance().saveApiKey(key);
        emit apiKeySet(key);
        m_statusLabel->setText("状态: 密钥已保存");
        m_statusLabel->setStyleSheet("font-size: 12px; color: #34d399; background: transparent; border: none;");
        QLabel* hint = m_apiHeader->findChild<QLabel*>("apiStatusHint");
        if (hint) {
            hint->setText("已配置");
            hint->setStyleSheet("font-size: 12px; color: #34d399; border: none; background: transparent;");
        }
    }
}

void SettingsPanel::onClearApi()
{
    AIEngine::instance().clearApiKey();
    m_apiKeyInput->clear();
    m_apiKey.clear();
    m_statusLabel->setText("状态: 未接入");
    m_statusLabel->setStyleSheet("font-size: 12px; color: #64748b; background: transparent; border: none;");
    QLabel* hint = m_apiHeader->findChild<QLabel*>("apiStatusHint");
    if (hint) {
        hint->setText("未接入");
        hint->setStyleSheet("font-size: 12px; color: #64748b; border: none; background: transparent;");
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
