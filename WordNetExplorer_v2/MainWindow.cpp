#include "MainWindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QLabel>
#include <QFrame>
#include <QStatusBar>
#include <QMessageBox>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("WordNet Explorer");
    resize(1300, 850);

    setStyleSheet(R"(
        QMainWindow {
            background: #0f172a;
        }
        QLabel {
            color: #e2e8f0;
        }
        QLineEdit {
            background: #1e293b;
            color: white;
            border: 2px solid #334155;
            border-radius: 12px;
            padding: 12px 16px;
            font-size: 14px;
        }
        QLineEdit:focus {
            border-color: #38bdf8;
        }
        QPushButton {
            background: #f87171;
            color: white;
            border: none;
            border-radius: 12px;
            padding: 12px 28px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background: #ef4444;
        }
        QStatusBar {
            background: #1e293b;
            color: #94a3b8;
            border-top: 1px solid #334155;
            padding: 4px 12px;
        }
    )");

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout* mainLayout = new QHBoxLayout(central);
    mainLayout->setSpacing(0);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    m_sidebar = new Sidebar(this);
    mainLayout->addWidget(m_sidebar);

    m_stack = new QStackedWidget(this);
    m_stack->setStyleSheet("background: #0f172a;");

    setupSearchPage();
    setupFavoritesPage();
    setupSettingsPage();

    mainLayout->addWidget(m_stack, 1);

    statusBar()->showMessage("就绪 - 请输入单词开始查询");

    connect(m_sidebar, &Sidebar::pageChanged, this, &MainWindow::onSidebarPageChanged);
    connect(m_searchBar, &SearchBar::searchRequested, this, &MainWindow::onSearch);
    connect(m_graphView, &WordGraphView::wordClicked, this, &MainWindow::onWordClicked);
    connect(m_flashCard, &FlashCard::favoriteClicked, this, &MainWindow::onFavoriteClicked);
    connect(m_settingsPanel, &SettingsPanel::apiKeySet, this, &MainWindow::onApiKeySet);

    // 收藏卡组的信号
    connect(m_favoritesPanel, &FavoritesPanel::startStudy, this, &MainWindow::onStartStudy);
    connect(m_favoritesPanel, &FavoritesPanel::startPractice, this, &MainWindow::onStartPractice);
    connect(m_favoritesPanel, &FavoritesPanel::viewStats, this, &MainWindow::onViewStats);

    // 初始化模拟词库
    m_mockDict["happy"] = {
        "happy", "adj. 感到快乐的；\n幸福的；满意的", "/ˈhæpi/",
        {"joyful", "cheerful", "delighted"},
        {"unhappy", "sad", "miserable"},
        {"happily", "happiness"},
        "She was happy to see her old friends again.",
        false
    };

    m_mockDict["run"] = {
        "run", "v. 跑；经营；运转", "/rʌn/",
        {"sprint", "jog", "dash"},
        {"walk", "stop", "stand"},
        {"ran", "running", "runner"},
        "I run every morning to stay healthy.",
        false
    };

    m_mockDict["beautiful"] = {
        "beautiful", "adj. 美丽的；出色的", "/ˈbjuːtɪfl/",
        {"pretty", "gorgeous", "stunning"},
        {"ugly", "plain", "hideous"},
        {"beauty", "beautifully"},
        "The sunset over the ocean was beautiful.",
        false
    };
}

void MainWindow::setupSearchPage()
{
    m_searchPage = new QWidget(this);
    m_searchPage->setStyleSheet("background: #0f172a;");

    QVBoxLayout* pageLayout = new QVBoxLayout(m_searchPage);
    pageLayout->setSpacing(16);
    pageLayout->setContentsMargins(20, 20, 20, 20);

    m_searchBar = new SearchBar(this);
    pageLayout->addWidget(m_searchBar);

    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setHandleWidth(2);
    splitter->setStyleSheet("QSplitter::handle { background: #334155; }");

    // 左侧面板
    QWidget* leftPanel = new QWidget(this);
    leftPanel->setStyleSheet("background: #1e293b; border-radius: 16px;");
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setSpacing(16);
    leftLayout->setContentsMargins(20, 20, 20, 20);

    m_flashCard = new FlashCard(leftPanel);
    leftLayout->addWidget(m_flashCard, 0, Qt::AlignHCenter);

    // 关联词统计
    QFrame* statsFrame = new QFrame(leftPanel);
    statsFrame->setStyleSheet("background: #0f172a; border-radius: 12px; padding: 12px;");
    QVBoxLayout* statsLayout = new QVBoxLayout(statsFrame);
    statsLayout->setSpacing(8);

    QLabel* statsTitle = new QLabel("关联词统计", statsFrame);
    statsTitle->setStyleSheet("font-size: 14px; font-weight: bold; color: #38bdf8;");
    statsTitle->setAlignment(Qt::AlignCenter);
    statsLayout->addWidget(statsTitle);

    m_synLabel = new QLabel("近义词: 0", statsFrame);
    m_synLabel->setStyleSheet("color: #38bdf8;");
    m_synLabel->setAlignment(Qt::AlignCenter);
    statsLayout->addWidget(m_synLabel);

    m_antLabel = new QLabel("反义词: 0", statsFrame);
    m_antLabel->setStyleSheet("color: #fbbf24;");
    m_antLabel->setAlignment(Qt::AlignCenter);
    statsLayout->addWidget(m_antLabel);

    m_formLabel = new QLabel("形近词: 0", statsFrame);
    m_formLabel->setStyleSheet("color: #34d399;");
    m_formLabel->setAlignment(Qt::AlignCenter);
    statsLayout->addWidget(m_formLabel);

    leftLayout->addWidget(statsFrame);
    leftLayout->addStretch();

    splitter->addWidget(leftPanel);
    splitter->setSizes({350, 650});

    // 右侧网络图
    QWidget* graphContainer = new QWidget(this);
    graphContainer->setStyleSheet("background: #1e293b; border-radius: 16px;");
    QVBoxLayout* graphLayout = new QVBoxLayout(graphContainer);
    graphLayout->setContentsMargins(16, 16, 16, 16);

    QWidget* legend = new QWidget(graphContainer);
    QHBoxLayout* legendLayout = new QHBoxLayout(legend);
    legendLayout->setSpacing(20);

    auto addLegend = [&](const QString& text, const QString& color) {
        QLabel* dot = new QLabel("●", legend);
        dot->setStyleSheet(QString("color: %1; font-size: 16px;").arg(color));
        QLabel* lbl = new QLabel(text, legend);
        lbl->setStyleSheet("color: #94a3b8; font-size: 12px;");
        legendLayout->addWidget(dot);
        legendLayout->addWidget(lbl);
    };

    addLegend("近义词", "#38bdf8");
    addLegend("反义词", "#fbbf24");
    addLegend("形近词", "#34d399");
    addLegend("中心词", "#f87171");
    legendLayout->addStretch();

    graphLayout->addWidget(legend);

    m_graphView = new WordGraphView(graphContainer);
    graphLayout->addWidget(m_graphView, 1);

    splitter->addWidget(graphContainer);

    pageLayout->addWidget(splitter, 1);

    m_stack->addWidget(m_searchPage);
}

void MainWindow::setupFavoritesPage()
{
    m_favoritesPanel = new FavoritesPanel(this);
    m_stack->addWidget(m_favoritesPanel);
}

void MainWindow::setupSettingsPage()
{
    m_settingsPanel = new SettingsPanel(this);
    m_stack->addWidget(m_settingsPanel);
}

void MainWindow::onSidebarPageChanged(SidebarPage page)
{
    switch(page) {
        case SidebarPage::Search:
            m_stack->setCurrentWidget(m_searchPage);
            statusBar()->showMessage("查询模式 - 输入单词查看关联网络");
            break;
        case SidebarPage::Favorites:
            m_stack->setCurrentWidget(m_favoritesPanel);
            statusBar()->showMessage("收藏卡组 - 管理卡组并进行背诵/练习/统计");
            break;
        case SidebarPage::Settings:
            m_stack->setCurrentWidget(m_settingsPanel);
            statusBar()->showMessage("设置 - 配置 API Key 等选项");
            break;
    }
}

void MainWindow::onSearch(const QString& word)
{
    WordEntry entry = mockQuery(word);
    m_currentWord = word;

    m_flashCard->setWordEntry(entry);

    m_synLabel->setText(QString("近义词: %1").arg(entry.synonyms.size()));
    m_antLabel->setText(QString("反义词: %1").arg(entry.antonyms.size()));
    m_formLabel->setText(QString("形近词: %1").arg(entry.related.size()));

    m_graphView->displayWord(entry);

    m_searchBar->setText(word);

    statusBar()->showMessage(QString("已查询: %1 | 近义词%2个 | 反义词%3个 | 形近词%4个")
        .arg(word).arg(entry.synonyms.size()).arg(entry.antonyms.size()).arg(entry.related.size()));
}

void MainWindow::onWordClicked(const QString& word)
{
    onSearch(word);
}

void MainWindow::onFavoriteClicked(bool isFav)
{
    if (!m_currentWord.isEmpty()) {
        if (m_mockDict.contains(m_currentWord)) {
            m_mockDict[m_currentWord].isFavorite = isFav;
        }
        statusBar()->showMessage(QString("%1 %2").arg(m_currentWord).arg(isFav ? "已加入收藏夹" : "已从收藏夹移除"));
    }
}

void MainWindow::onStartStudy(const QString& deckName)
{
    statusBar()->showMessage(QString("开始背诵卡组: %1").arg(deckName));
    QMessageBox::information(this, "背诵", QString("开始背诵卡组: %1\n\n（功能预留，等待后端实现）").arg(deckName));
}

void MainWindow::onStartPractice(const QString& deckName)
{
    statusBar()->showMessage(QString("开始填空练习: %1").arg(deckName));
    QMessageBox::information(this, "练习", QString("开始填空练习: %1\n\n（功能预留，等待后端实现）").arg(deckName));
}

void MainWindow::onViewStats(const QString& deckName)
{
    statusBar()->showMessage(QString("查看学习统计: %1").arg(deckName));
    QMessageBox::information(this, "统计", QString("查看卡组统计: %1\n\n（功能预留，等待后端实现）").arg(deckName));
}

void MainWindow::onApiKeySet(const QString& key)
{
    Q_UNUSED(key)
    statusBar()->showMessage("API Key 已设置 - 等待后端接入验证");
}

WordEntry MainWindow::mockQuery(const QString& word)
{
    QString lowerWord = word.toLower();
    if (m_mockDict.contains(lowerWord)) {
        return m_mockDict[lowerWord];
    }

    WordEntry entry;
    entry.word = word;
    entry.phonetic = "[音标待补充]";
    entry.meaning = "[释义待补充]";
    entry.example = "[例句待补充]";
    entry.synonyms = {"similar", "related", "like"};
    entry.antonyms = {"opposite", "unlike"};
    entry.related = {word + "ly", word + "ness", word + "ed"};
    entry.isFavorite = false;

    return entry;
}
