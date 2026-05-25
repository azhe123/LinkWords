#include "FavoritesPanel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QGraphicsDropShadowEffect>

// ========== DeckCard 实现 ==========
DeckCard::DeckCard(const QString& deckName, int wordCount, QWidget* parent)
    : QFrame(parent), m_deckName(deckName), m_wordCount(wordCount)
{
    setFixedSize(280, 200);
    setFrameShape(QFrame::NoFrame);
    setStyleSheet(R"(
        DeckCard {
            background: #1e293b;
            border-radius: 16px;
            border: 1px solid #334155;
        }
        DeckCard:hover {
            border: 1px solid #00d4ff;
        }
    )");

    // 阴影效果
    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(20);
    shadow->setColor(QColor(0, 0, 0, 80));
    shadow->setOffset(0, 4);
    setGraphicsEffect(shadow);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(12);
    mainLayout->setContentsMargins(20, 16, 20, 16);

    // 卡组名称
    QLabel* nameLabel = new QLabel(deckName, this);
    nameLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #f87171; background: transparent; border: none;");
    mainLayout->addWidget(nameLabel);

    // 单词数量
    QLabel* countLabel = new QLabel(QString("%1 个单词").arg(wordCount), this);
    countLabel->setStyleSheet("font-size: 13px; color: #94a3b8; background: transparent; border: none;");
    mainLayout->addWidget(countLabel);

    // 分隔线
    QFrame* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background: #334155; max-height: 1px;");
    mainLayout->addWidget(line);

    // 按钮区域
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(8);

    // 背诵按钮
    QPushButton* studyBtn = new QPushButton("📖 背诵", this);
    studyBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a;
            color: #00d4ff;
            border: 1px solid #00d4ff;
            border-radius: 8px;
            padding: 6px 12px;
            font-size: 11px;
        }
        QPushButton:hover {
            background: #00d4ff;
            color: #0f172a;
        }
    )");
    connect(studyBtn, &QPushButton::clicked, this, [this]() { emit studyClicked(); });
    btnLayout->addWidget(studyBtn);

    // 练习按钮
    QPushButton* practiceBtn = new QPushButton("✏️ 练习", this);
    practiceBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a;
            color: #34d399;
            border: 1px solid #34d399;
            border-radius: 8px;
            padding: 6px 12px;
            font-size: 11px;
        }
        QPushButton:hover {
            background: #34d399;
            color: #0f172a;
        }
    )");
    connect(practiceBtn, &QPushButton::clicked, this, [this]() { emit practiceClicked(); });
    btnLayout->addWidget(practiceBtn);

    // 统计按钮
    QPushButton* statsBtn = new QPushButton("📊 统计", this);
    statsBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a;
            color: #fbbf24;
            border: 1px solid #fbbf24;
            border-radius: 8px;
            padding: 6px 12px;
            font-size: 11px;
        }
        QPushButton:hover {
            background: #fbbf24;
            color: #0f172a;
        }
    )");
    connect(statsBtn, &QPushButton::clicked, this, [this]() { emit statsClicked(); });
    btnLayout->addWidget(statsBtn);

    mainLayout->addLayout(btnLayout);

    // 导出按钮（底部）
    QPushButton* exportBtn = new QPushButton("📥 导出 Anki 卡组", this);
    exportBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #64748b;
            border: 1px dashed #475569;
            border-radius: 8px;
            padding: 6px;
            font-size: 11px;
        }
        QPushButton:hover {
            color: #00d4ff;
            border-color: #00d4ff;
        }
    )");
    connect(exportBtn, &QPushButton::clicked, this, [this]() { emit exportClicked(); });
    mainLayout->addWidget(exportBtn);

    mainLayout->addStretch();
}

// ========== FavoritesPanel 实现 ==========
FavoritesPanel::FavoritesPanel(QWidget* parent) : QWidget(parent)
{
    setupUI();

    // 添加示例卡组（实际应从后端加载）
    addDeckCard("四级核心词汇", 45);
    addDeckCard("雅思高频词", 32);
    addDeckCard("我的收藏", 12);
}

void FavoritesPanel::setupUI()
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    // 标题栏
    QHBoxLayout* titleLayout = new QHBoxLayout();

    QLabel* icon = new QLabel("⭐", this);
    icon->setStyleSheet("font-size: 32px; background: transparent; border: none;");
    titleLayout->addWidget(icon);

    QLabel* title = new QLabel("我的收藏卡组", this);
    title->setStyleSheet("font-size: 24px; font-weight: bold; color: #fbbf24; background: transparent; border: none;");
    titleLayout->addWidget(title);
    titleLayout->addStretch();

    // 新建卡组按钮
    m_createBtn = new QPushButton("➕ 新建卡组", this);
    m_createBtn->setStyleSheet(R"(
        QPushButton {
            background: #00d4ff;
            color: #0f172a;
            border: none;
            border-radius: 10px;
            padding: 10px 20px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background: #33ddff;
        }
    )");
    connect(m_createBtn, &QPushButton::clicked, this, &FavoritesPanel::createNewDeck);
    titleLayout->addWidget(m_createBtn);

    mainLayout->addLayout(titleLayout);

    // 说明文字
    QLabel* hint = new QLabel("每个卡组都可以进行背诵、填空练习和学习统计", this);
    hint->setStyleSheet("font-size: 13px; color: #64748b; background: transparent; border: none; margin-bottom: 10px;");
    mainLayout->addWidget(hint);

    // 滚动区域（容纳卡组卡片）
    QScrollArea* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("background: transparent; border: none;");
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_decksContainer = new QWidget();
    m_decksContainer->setStyleSheet("background: transparent;");
    m_decksLayout = new QVBoxLayout(m_decksContainer);
    m_decksLayout->setSpacing(16);
    m_decksLayout->setAlignment(Qt::AlignTop);
    m_decksLayout->setContentsMargins(0, 0, 0, 0);

    // 卡片网格布局
    m_decksLayout->addStretch();

    scroll->setWidget(m_decksContainer);
    mainLayout->addWidget(scroll);

    // 预留接口说明
    QLabel* reserved = new QLabel("预留接口: addToFavorites() | removeFromFavorites() | getFavorites() | exportToAnki()", this);
    reserved->setStyleSheet("font-size: 11px; color: #475569; background: transparent; border: none;");
    reserved->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(reserved);
}

void FavoritesPanel::addDeckCard(const QString& name, int count)
{
    // 创建水平布局来放卡片（每行多个）
    QHBoxLayout* rowLayout = nullptr;

    // 获取最后一个布局项，如果是水平布局就复用
    int itemCount = m_decksLayout->count();
    if (itemCount > 1) {
        QLayoutItem* lastItem = m_decksLayout->itemAt(itemCount - 2);
        if (lastItem && lastItem->layout()) {
            rowLayout = qobject_cast<QHBoxLayout*>(lastItem->layout());
        }
    }

    // 如果没有行布局或行已满（3个卡片），创建新行
    if (!rowLayout || rowLayout->count() >= 3) {
        rowLayout = new QHBoxLayout();
        rowLayout->setSpacing(16);
        rowLayout->setAlignment(Qt::AlignLeft);

        // 在 stretch 之前插入
        m_decksLayout->insertLayout(m_decksLayout->count() - 1, rowLayout);
    }

    DeckCard* card = new DeckCard(name, count, this);
    connect(card, &DeckCard::studyClicked, this, [this, name]() { onDeckStudy(name); });
    connect(card, &DeckCard::practiceClicked, this, [this, name]() { onDeckPractice(name); });
    connect(card, &DeckCard::statsClicked, this, [this, name]() { onDeckStats(name); });
    connect(card, &DeckCard::exportClicked, this, [this, name]() { onDeckExport(name); });

    rowLayout->addWidget(card);
}

void FavoritesPanel::onDeckStudy(const QString& deckName)
{
    emit startStudy(deckName);
}

void FavoritesPanel::onDeckPractice(const QString& deckName)
{
    emit startPractice(deckName);
}

void FavoritesPanel::onDeckStats(const QString& deckName)
{
    emit viewStats(deckName);
}

void FavoritesPanel::onDeckExport(const QString& deckName)
{
    Q_UNUSED(deckName)
    // TODO: 导出 Anki
}

void FavoritesPanel::createNewDeck()
{
    // TODO: 弹出对话框输入卡组名
    addDeckCard("新卡组", 0);
}

void FavoritesPanel::addToFavorites(const WordEntry& entry)
{
    Q_UNUSED(entry)
}

void FavoritesPanel::removeFromFavorites(const QString& word)
{
    Q_UNUSED(word)
}

QVector<WordEntry> FavoritesPanel::getFavorites()
{
    return QVector<WordEntry>();
}

bool FavoritesPanel::isFavorite(const QString& word)
{
    Q_UNUSED(word)
    return false;
}

void FavoritesPanel::exportToAnki()
{
}
