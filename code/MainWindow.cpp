#include "MainWindow.h"
#include "StudyRecorder.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QLabel>
#include <QFrame>
#include <QMessageBox>
#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QStringList>
#include <QPropertyAnimation>
#include <QJsonDocument>
#include <QJsonObject>
#include <random>
#include <QJsonArray>
#include <QCoreApplication>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    setWindowTitle("LinkWords - 单词关联学习系统");
    resize(1300, 850);
    setWindowState(Qt::WindowMaximized);

    setStyleSheet(R"(
        QMainWindow { background: #0f172a; }
        QLabel { color: #e2e8f0; }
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

    // 加载页放在最前
    m_loadingWidget = new LoadingWidget(this);
    m_stack->addWidget(m_loadingWidget);

    setupHomePage();
    setupSearchPage();
    setupFavoritesPage();
    setupRecitePage();
    setupClozePage();
    setupStatsPage();
    setupSettingsPage();

    mainLayout->addWidget(m_stack, 1);

    // 默认显示加载页
    m_stack->setCurrentWidget(m_loadingWidget);

    // 信号连接
    connect(m_sidebar, &Sidebar::pageChanged, this, &MainWindow::onSidebarPageChanged);
    connect(m_homeSearchBar, &SearchBar::searchRequested, this, &MainWindow::onSearch);
    connect(m_graphView, &WordGraphView::wordClicked, this, &MainWindow::onWordClicked);
    connect(m_flashCard, &FlashCard::favoriteClicked, this, &MainWindow::onFavoriteClicked);
    connect(m_flashCard, &FlashCard::generateAiExample, this, [this](const QString& word) {
        AIEngine::instance().generateExampleSentence(word);
    });
    connect(&AIEngine::instance(), &AIEngine::exampleReady,
            this, &MainWindow::onAiExampleGenerated);

    // 收藏面板信号（多卡组选择模式）
    connect(m_favoritesPanel, &FavoritesPanel::startStudy, this, &MainWindow::onStartStudy);
    connect(m_favoritesPanel, &FavoritesPanel::startCloze, this, &MainWindow::onStartCloze);
    connect(m_favoritesPanel, &FavoritesPanel::decksChanged, this, &MainWindow::onDecksChanged);
    connect(m_favoritesPanel, &FavoritesPanel::searchRequested, this, [this](const QString& word) {
        onSearch(word);
        m_stack->setCurrentWidget(m_searchPage);
        m_sidebar->setActivePage(SidebarPage::Search);
    });

    // 加载进度 → LoadingWidget
    connect(&BackendManager::instance(), &BackendManager::loadingProgress,
            this, [this](int current, int total) {
        m_loadingWidget->setProgress(current, total);
    });

    // 显示窗口后再异步加载词库（避免大文件阻塞 UI）
    QTimer::singleShot(0, this, [this]() {
        auto findJson = []() -> QString {
            QStringList startDirs = {
                QApplication::applicationDirPath(),
                QDir::currentPath()
            };
            for (const auto& dir : startDirs) {
                QDir d(dir);
                for (int i = 0; i < 5; ++i) {
                    QString candidate = d.absoluteFilePath("merged_wordnet.json");
                    if (QFileInfo::exists(candidate)) {
                        return QFileInfo(candidate).absoluteFilePath();
                    }
                    if (!d.cdUp()) break;
                }
            }
            return {};
        };
        QString jsonPath = findJson();
        if (jsonPath.isEmpty()) {
            m_loadingWidget->setProgress(0, 1);
            return;
        }

        connect(&BackendManager::instance(), &BackendManager::wordNetLoaded,
                this, [this](bool success) {
            m_backendReady = success;
            m_backendWarning->setVisible(!success);
            m_loadingWidget->setFinished();
            if (success) {
                filterMissingWords();
                showStatus(QString("就绪 - 词库已加载 (%1 个单词)")
                    .arg(BackendManager::instance().wordCount()));
                QTimer::singleShot(600, this, [this]() {
                    m_stack->setCurrentWidget(m_homePage);
                    m_sidebar->setActivePage(SidebarPage::Home);
                    showRandomGreeting();
                });
            } else {
                showStatus("词库加载失败");
                QTimer::singleShot(600, this, [this]() {
                    m_stack->setCurrentWidget(m_homePage);
                    m_sidebar->setActivePage(SidebarPage::Home);
                    showRandomGreeting();
                });
            }
        }, Qt::SingleShotConnection);

        BackendManager::instance().init(jsonPath);
    });

    if (AIEngine::instance().hasApiKey()) {
        showStatus("API Key 已配置");
    }

    connect(&AIEngine::instance(), &AIEngine::aiRequestFailed, this, [this](const QString& err) {
        showStatus("AI 错误: " + err);
    });

    // 加载已保存的卡组
    loadDecks();
}

void MainWindow::setupHomePage()
{
    m_homePage = new QWidget(this);
    m_homePage->setStyleSheet("background: #0f172a;");

    QVBoxLayout* layout = new QVBoxLayout(m_homePage);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(16);

    QLabel* title = new QLabel("LinkWords", m_homePage);
    title->setStyleSheet("font-size: 36px; font-weight: bold; color: #f87171;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel* subtitle = new QLabel("单词关联学习系统", m_homePage);
    subtitle->setStyleSheet("font-size: 14px; color: #94a3b8;");
    subtitle->setAlignment(Qt::AlignCenter);
    layout->addWidget(subtitle);

    layout->addSpacing(30);

    m_homeSearchBar = new SearchBar(m_homePage);
    m_homeSearchBar->setFixedWidth(400);
    layout->addWidget(m_homeSearchBar, 0, Qt::AlignCenter);

    m_notFoundHint = new QLabel("词库中没有这个单词", m_homePage);
    m_notFoundHint->setStyleSheet("color: #f87171; font-size: 13px; border: none; padding: 4px;");
    m_notFoundHint->setAlignment(Qt::AlignCenter);
    m_notFoundHint->setVisible(false);
    layout->addWidget(m_notFoundHint, 0, Qt::AlignCenter);

    // 随机问候语
    m_greetingLabel = new QLabel(m_homePage);
    m_greetingLabel->setStyleSheet("font-size: 14px; color: #64748b; border: none; padding: 4px; font-style: italic;");
    m_greetingLabel->setAlignment(Qt::AlignCenter);
    m_greetingLabel->setVisible(false);
    layout->addWidget(m_greetingLabel, 0, Qt::AlignCenter);

    m_stack->addWidget(m_homePage);
}

void MainWindow::showRandomGreeting()
{
    const QStringList greetings = {
        "你好，今天要查些什么？",
        "今天想探索哪个单词？",
        "又见面了，开始查词吧！",
        "输入单词，发现语言的奥秘",
        "今天也要加油学习英语哦",
        "每一个单词都是一扇新的大门",
    };
    static std::default_random_engine rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, greetings.size() - 1);
    m_greetingLabel->setText(greetings[dist(rng)]);
    m_greetingLabel->setVisible(true);
}

void MainWindow::setupSearchPage()
{
    m_searchPage = new QWidget(this);
    m_searchPage->setStyleSheet("background: #0f172a;");

    QVBoxLayout* pageLayout = new QVBoxLayout(m_searchPage);
    pageLayout->setSpacing(16);
    pageLayout->setContentsMargins(20, 20, 20, 20);

    m_backendWarning = new QLabel("词库未加载：未找到 merged_wordnet.json 文件\n请将词库文件放在程序运行目录", this);
    m_backendWarning->setStyleSheet(R"(
        QLabel {
            background: #451a1a;
            color: #fca5a5;
            border: 1px solid #dc2626;
            border-radius: 8px;
            padding: 12px 16px;
            font-size: 13px;
        }
    )");
    m_backendWarning->setWordWrap(true);
    m_backendWarning->setVisible(false);
    pageLayout->addWidget(m_backendWarning);

    QSplitter* splitter = new QSplitter(Qt::Horizontal, this);
    splitter->setHandleWidth(2);
    splitter->setStyleSheet("QSplitter::handle { background: #334155; }");

    // 左侧面板
    m_searchLeftPanel = new QWidget(this);
    m_searchLeftPanel->setStyleSheet("background: #1e293b; border-radius: 16px;");
    QVBoxLayout* leftLayout = new QVBoxLayout(m_searchLeftPanel);
    leftLayout->setSpacing(16);
    leftLayout->setContentsMargins(20, 20, 20, 20);

    // 后退按钮
    m_backBtn = new QPushButton("← 返回上一个词", m_searchLeftPanel);
    m_backBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent;
            color: #94a3b8;
            border: 1px solid #334155;
            border-radius: 6px;
            padding: 6px 14px;
            font-size: 13px;
            text-align: left;
        }
        QPushButton:hover { color: #00d4ff; border-color: #00d4ff; }
    )");
    m_backBtn->setVisible(false);
    connect(m_backBtn, &QPushButton::clicked, this, &MainWindow::onBackClicked);
    leftLayout->addWidget(m_backBtn, 0, Qt::AlignLeft);

    m_flashCard = new FlashCard(m_searchLeftPanel);
    leftLayout->addWidget(m_flashCard, 1);
    // 不再需要 addStretch，卡片填满剩余空间

    splitter->addWidget(m_searchLeftPanel);
    splitter->setSizes({350, 650});

    // 右侧网络图
    m_searchGraphContainer = new QWidget(this);
    m_searchGraphContainer->setStyleSheet("background: #1e293b; border-radius: 16px;");
    QVBoxLayout* graphLayout = new QVBoxLayout(m_searchGraphContainer);
    graphLayout->setContentsMargins(16, 16, 16, 16);

    QWidget* legend = new QWidget(m_searchGraphContainer);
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
    addLegend("语义关联", "#a78bfa");
    addLegend("中心词", "#f87171");
    legendLayout->addStretch();

    graphLayout->addWidget(legend);

    m_graphView = new WordGraphView(m_searchGraphContainer);
    graphLayout->addWidget(m_graphView, 1);

    m_searchSplitter = splitter;
    splitter->addWidget(m_searchGraphContainer);

    pageLayout->addWidget(splitter, 1);

    m_stack->addWidget(m_searchPage);
}

void MainWindow::setupFavoritesPage()
{
    m_favoritesPanel = new FavoritesPanel(this);
    m_stack->addWidget(m_favoritesPanel);
}

void MainWindow::setupRecitePage()
{
    m_recitePanel = new RecitePanel(this);
    connect(m_recitePanel, &RecitePanel::reciteFinished, this, &MainWindow::onReciteFinished);
    connect(m_recitePanel, &RecitePanel::returnToFavorites, this, [this]() {
        // 清空会话——卡组已在 FavoritesPanel 中更新保存，避免旧 session 覆盖已合并的卡组
        m_sessionWords.clear();
        m_sessionDeckName.clear();
        m_favoritesPanel->loadDecks(m_decks);
        m_stack->setCurrentWidget(m_favoritesPanel);
        m_sidebar->setActivePage(SidebarPage::Favorites);
        showStatus("收藏卡组");
    });
    m_stack->addWidget(m_recitePanel);
}

void MainWindow::setupClozePage()
{
    m_clozePanel = new ClozePanel(this);
    connect(m_clozePanel, &ClozePanel::clozeFinished, this, [this]() {
        showStatus("完型检测完成！");
    });
    connect(m_clozePanel, &ClozePanel::returnFromCloze, this, [this]() {
        m_sessionWords.clear();
        m_sessionDeckName.clear();
        filterMissingWords();
        m_favoritesPanel->loadDecks(m_decks);
        m_stack->setCurrentWidget(m_favoritesPanel);
        m_sidebar->setActivePage(SidebarPage::Favorites);
        showStatus("收藏卡组");
    });
    m_stack->addWidget(m_clozePanel);
}

void MainWindow::setupStatsPage()
{
    m_statsPanel = new StatisticsPanel(this);
    m_stack->addWidget(m_statsPanel);
}

void MainWindow::setupSettingsPage()
{
    m_settingsPanel = new SettingsPanel(this);
    connect(m_settingsPanel, &SettingsPanel::apiKeySet, this, [this](const QString& key) {
        Q_UNUSED(key)
        showStatus("API Key 已保存");
    });
    m_stack->addWidget(m_settingsPanel);
}

void MainWindow::showStatus(const QString& msg)
{
    statusBar()->showMessage(msg);
}

void MainWindow::saveDecks()
{
    QString dir = QCoreApplication::applicationDirPath() + "/data";
    QDir().mkpath(dir);
    QString path = dir + "/decks.json";

    QJsonObject root;
    // 单词数据
    QJsonObject decksObj;
    for (auto it = m_decks.begin(); it != m_decks.end(); ++it) {
        QJsonArray arr;
        for (const auto& w : it.value())
            arr.append(w);
        decksObj[it.key()] = arr;
    }
    root["decks"] = decksObj;

    // 元数据（时间戳 + 置顶状态）
    QJsonObject metaObj;
    auto deckMeta = m_favoritesPanel->deckMeta();
    for (auto it = deckMeta.begin(); it != deckMeta.end(); ++it) {
        QJsonObject m;
        m["timestamp"] = it.value().timestamp;
        m["pinned"] = it.value().pinned;
        metaObj[it.key()] = m;
    }
    root["meta"] = metaObj;

    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(QJsonDocument(root).toJson());
        file.close();
    }
}

void MainWindow::loadDecks()
{
    QString path = QCoreApplication::applicationDirPath() + "/data/decks.json";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        // 没有保存的卡组时，从收藏列表恢复一个默认卡组
        QStringList favs = BackendManager::instance().getFavorites();
        if (!favs.isEmpty()) {
            QString name = favs.first();
            m_decks[name] = favs;
        }
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    m_decks.clear();
    QJsonObject root = doc.object();

    // 兼容旧格式（直接是卡组映射）和新格式（含 "decks" + "meta"）
    QJsonObject decksObj;
    if (root.contains("decks"))
        decksObj = root["decks"].toObject();
    else
        decksObj = root;  // 旧格式

    for (auto it = decksObj.begin(); it != decksObj.end(); ++it) {
        QStringList words;
        QJsonArray arr = it.value().toArray();
        for (const auto& v : arr)
            words.append(v.toString());
        m_decks[it.key()] = words;
    }

    // 加载元数据
    if (root.contains("meta")) {
        QMap<QString, FavoritesPanel::DeckMeta> meta;
        QJsonObject metaObj = root["meta"].toObject();
        for (auto it = metaObj.begin(); it != metaObj.end(); ++it) {
            QJsonObject m = it.value().toObject();
            FavoritesPanel::DeckMeta dm;
            dm.timestamp = m["timestamp"].toInteger();
            dm.pinned = m["pinned"].toBool();
            meta[it.key()] = dm;
        }
        m_favoritesPanel->setDeckMeta(meta);
    }
}

WordEntry MainWindow::lookupWord(const QString& word)
{
    if (!m_backendReady) {
        WordEntry entry;
        entry.word = word;
        entry.meaning = "[词库未加载]";
        entry.phonetic = "";
        return entry;
    }
    return BackendManager::instance().lookupWord(word);
}

void MainWindow::filterMissingWords()
{
    if (!m_backendReady) return;
    for (auto it = m_decks.begin(); it != m_decks.end(); ) {
        QStringList filtered;
        for (const QString& w : it.value()) {
            if (BackendManager::instance().wordExists(w))
                filtered.append(w);
        }
        if (filtered.isEmpty()) {
            it = m_decks.erase(it);
        } else {
            it.value() = filtered;
            ++it;
        }
    }
}

void MainWindow::onSidebarPageChanged(SidebarPage page)
{
    switch(page) {
        case SidebarPage::Home:
            // 保存当前会话再重置
            if (!m_sessionDeckName.isEmpty() && !m_sessionWords.isEmpty()) {
                m_decks[m_sessionDeckName] = m_sessionWords;
            }
            m_sessionWords.clear();
            m_sessionDeckName.clear();
            m_homeSearchBar->clear();
            m_stack->setCurrentWidget(m_homePage);
            showRandomGreeting();
            showStatus("首页 - 输入单词开始探索");
            break;
        case SidebarPage::Search:
            m_stack->setCurrentWidget(m_searchPage);
            showStatus("查询模式 - 点击节点可继续探索");
            break;
        case SidebarPage::Favorites:
            // 确保当前会话已保存
            if (!m_sessionDeckName.isEmpty() && !m_sessionWords.isEmpty()) {
                m_decks[m_sessionDeckName] = m_sessionWords;
                saveDecks();
            }
            filterMissingWords();
            m_favoritesPanel->loadDecks(m_decks);
            m_stack->setCurrentWidget(m_favoritesPanel);
            showStatus("收藏卡组");
            break;
        case SidebarPage::Settings:
            m_stack->setCurrentWidget(m_settingsPanel);
            showStatus("设置");
            break;
    }
}

void MainWindow::onSearch(const QString& word)
{
    bool fromHome = (m_stack->currentWidget() == m_homePage);

    // 搜索历史：非首页、非回退导航、单词有变化时记录
    if (!fromHome && !m_isBackNavigation && !m_currentWord.isEmpty() && word != m_currentWord) {
        m_searchHistory.append(m_currentWord);
    }
    m_isBackNavigation = false;

    if (fromHome) {
        // 检查单词是否在词库中
        if (!BackendManager::instance().wordExists(word)) {
            m_notFoundHint->setVisible(true);
            QTimer::singleShot(3000, this, [this]() { m_notFoundHint->setVisible(false); });
            return;
        }
        m_notFoundHint->setVisible(false);

        // 新搜索会话：清空上一轮收藏
        if (!m_sessionDeckName.isEmpty() && !m_sessionWords.isEmpty()) {
            m_decks[m_sessionDeckName] = m_sessionWords;
        }
        m_sessionWords.clear();
        m_sessionDeckName.clear();
    }

    WordEntry entry = lookupWord(word);
    m_currentWord = word;

    m_flashCard->setWordEntry(entry, fromHome);

    if (m_backendReady) {
        auto related = BackendManager::instance().getGraphRelated(word, 20);
        m_graphView->displayRelatedWords(word, related);
    } else {
        m_graphView->displayWord(entry);
    }

    showStatus(QString("已查询: %1").arg(word));

    // 每次搜索后自动保存卡组
    if (!m_sessionDeckName.isEmpty() && !m_sessionWords.isEmpty()) {
        m_decks[m_sessionDeckName] = m_sessionWords;
        saveDecks();
    }

    if (fromHome) {
        // 渐隐首页后切换到搜索结果页
        auto* effect = new QGraphicsOpacityEffect(m_homePage);
        m_homePage->setGraphicsEffect(effect);
        auto* anim = new QPropertyAnimation(effect, "opacity");
        anim->setDuration(300);
        anim->setStartValue(1.0);
        anim->setEndValue(0.0);
        connect(anim, &QPropertyAnimation::finished, this, [this, effect]() {
            effect->setOpacity(1.0);
            m_homePage->setGraphicsEffect(nullptr);
            m_sidebar->setActivePage(SidebarPage::Search);
            m_stack->setCurrentWidget(m_searchPage);
        });
        anim->start();
        // 动画结束后删除
        connect(anim, &QPropertyAnimation::finished, anim, &QObject::deleteLater);
    }

    // 更新后退按钮可见性
    if (m_backBtn)
        m_backBtn->setVisible(!m_searchHistory.isEmpty());
}

void MainWindow::onWordClicked(const QString& word, QPointF scenePos)
{
    Q_UNUSED(scenePos)
    // 邻近单词点击后直接搜索，图谱自动将新词平移到中心展开
    onSearch(word);
}

void MainWindow::onBackClicked()
{
    if (m_searchHistory.isEmpty()) return;
    QString prevWord = m_searchHistory.takeLast();
    m_isBackNavigation = true;
    onSearch(prevWord);
}

void MainWindow::onFavoriteClicked(bool isFav)
{
    if (!m_currentWord.isEmpty()) {
        if (isFav) {
            BackendManager::instance().addFavorite(m_currentWord);
            // 会话跟踪：将收藏的单词加入当前搜索会话
            if (!m_sessionWords.contains(m_currentWord)) {
                m_sessionWords.append(m_currentWord);
            }
            // 以第一个收藏的单词命名卡组
            if (m_sessionDeckName.isEmpty()) {
                m_sessionDeckName = m_currentWord;
            }
        } else {
            BackendManager::instance().removeFavorite(m_currentWord);
            m_sessionWords.removeAll(m_currentWord);
            // 从已保存的所有卡组中移除该单词
            for (auto it = m_decks.begin(); it != m_decks.end(); ++it)
                it.value().removeAll(m_currentWord);
            // 清理空卡组
            for (auto it = m_decks.begin(); it != m_decks.end(); ) {
                if (it.value().isEmpty())
                    it = m_decks.erase(it);
                else
                    ++it;
            }
            saveDecks();
            // 如果取消的是卡组名单词，重命名卡组
            if (m_sessionDeckName == m_currentWord && !m_sessionWords.isEmpty()) {
                m_sessionDeckName = m_sessionWords.first();
            } else if (m_sessionDeckName == m_currentWord && m_sessionWords.isEmpty()) {
                m_sessionDeckName.clear();
            }
        }

        showStatus(QString("%1 %2").arg(m_currentWord).arg(isFav ? "已加入收藏" : "已取消收藏"));
    }
}

void MainWindow::onAiExampleGenerated(const QString& word, const QString& example,
                                       const QString& translation, const QString& quiz,
                                       const QString& answer)
{
    Q_UNUSED(quiz)
    Q_UNUSED(answer)
    Q_UNUSED(translation)

    if (m_clozeGenerating) {
        WordEntry entry = lookupWord(word);
        entry.example = example;
        m_clozeEntries.append(entry);

        // 检查是否所有单词的例句都已收到（批次模式一次性返回全部）
        if (m_clozeEntries.size() >= m_clozeWords.size()) {
            m_clozeGenerating = false;
            m_clozePanel->startCloze(m_clozeEntries);
            m_stack->setCurrentWidget(m_clozePanel);
            showStatus(QString("完型检测: %1 个单词").arg(m_clozeWords.size()));
        } else {
            m_loadingWidget->setProgress(m_clozeEntries.size(), m_clozeWords.size());
            m_loadingWidget->setStatusText(
                QString("正在生成例句 (%1/%2)…").arg(m_clozeEntries.size()).arg(m_clozeWords.size()));
        }
        return;
    }

    if (word == m_currentWord) {
        m_flashCard->setAiExample(example, translation);
        showStatus("AI 例句已生成");
    }
}

// ============================================================
// 卡组操作
// ============================================================
void MainWindow::onStartStudy(const QStringList& words)
{
    if (words.isEmpty()) return;
    QVector<WordEntry> deck;
    for (const QString& word : words) {
        if (m_backendReady && !BackendManager::instance().wordExists(word))
            continue;
        deck.append(lookupWord(word));
    }
    if (deck.isEmpty()) {
        showStatus("没有可背诵的单词（所选卡组中的单词不在词库中）");
        return;
    }
    m_recitePanel->startRecite(deck);
    m_stack->setCurrentWidget(m_recitePanel);
    showStatus(QString("开始背诵: %1 个单词").arg(deck.size()));
}

void MainWindow::onStartCloze(const QStringList& words)
{
    if (words.isEmpty()) return;
    // 过滤词库中不存在的单词
    QStringList validWords;
    for (const QString& w : words) {
        if (m_backendReady && !BackendManager::instance().wordExists(w))
            continue;
        validWords.append(w);
    }
    if (validWords.isEmpty()) {
        showStatus("没有可检测的单词（所选卡组中的单词不在词库中）");
        return;
    }
    m_clozeWords = validWords;
    m_clozeEntries.clear();
    m_clozeGenerating = true;

    // 先收集已有例句的单词
    QStringList needAi;
    for (const QString& word : words) {
        WordEntry entry = lookupWord(word);
        if (!entry.example.isEmpty()) {
            m_clozeEntries.append(entry);
        } else {
            needAi.append(word);
        }
    }

    if (needAi.isEmpty()) {
        // 全部已有例句
        m_clozeGenerating = false;
        m_clozePanel->startCloze(m_clozeEntries);
        m_stack->setCurrentWidget(m_clozePanel);
        showStatus(QString("完型检测: %1 个单词").arg(words.size()));
        return;
    }

    // 检查 API Key
    if (!AIEngine::instance().hasApiKey()) {
        m_clozeGenerating = false;
        showStatus("请先在设置中输入 API Key 以生成例句");
        return;
    }

    // 显示进度页面
    int total = words.size();
    int done = total - needAi.size();
    m_loadingWidget->setStatusText("正在批量生成例句...");
    m_loadingWidget->setProgress(done, total);
    m_stack->setCurrentWidget(m_loadingWidget);

    // 一次性请求 AI 为所有缺失例句的单词生成
    AIEngine::instance().generateBatchSentences(needAi);
}

// 不再需要 requestNextClozeSentence（逐词请求已替换为批量请求）

void MainWindow::onViewStats(const QString& deckName, const QStringList& words)
{
    Q_UNUSED(deckName)
    m_statsPanel->refresh(words);
    m_stack->setCurrentWidget(m_statsPanel);
    showStatus(QString("学习统计 - %1").arg(deckName));
}

void MainWindow::onReciteFinished()
{
    showStatus("背诵完成！");
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    // 关闭前保存卡组
    if (!m_sessionDeckName.isEmpty() && !m_sessionWords.isEmpty()) {
        m_decks[m_sessionDeckName] = m_sessionWords;
    }
    saveDecks();
    QApplication::quit();
    event->accept();
}

void MainWindow::onDecksChanged(const QMap<QString, QStringList>& decks)
{
    m_decks = decks;
    saveDecks();  // saveDecks 内部会从 FavoritesPanel 获取元数据
}
