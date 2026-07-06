#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include <QStatusBar>
#include <QTimer>
#include <QMap>
#include <QStringList>
#include <QGraphicsOpacityEffect>
#include <QPushButton>
#include <QSplitter>
#include <QCloseEvent>
#include "Sidebar.h"
#include "SearchBar.h"
#include "FlashCard.h"
#include "WordGraphView.h"
#include "FavoritesPanel.h"
#include "RecitePanel.h"
#include "StatisticsPanel.h"
#include "SettingsPanel.h"
#include "BackendManager.h"
#include "AIEngine.h"
#include "LoadingWidget.h"
#include "ClozePanel.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onSidebarPageChanged(SidebarPage page);
    void onSearch(const QString& word);
    void onWordClicked(const QString& word, QPointF scenePos);
    void onBackClicked();
    void onFavoriteClicked(bool isFav);
    void onAiExampleGenerated(const QString& word, const QString& example,
                               const QString& translation, const QString& quiz,
                               const QString& answer);
    void onStartStudy(const QStringList& words);
    void onStartCloze(const QStringList& words);
    void onViewStats(const QString& deckName, const QStringList& words);
    void onReciteFinished();
    void onDecksChanged(const QMap<QString, QStringList>& decks);

private:
    void setupHomePage();
    void setupSearchPage();
    void setupFavoritesPage();
    void setupRecitePage();
    void setupClozePage();
    void setupStatsPage();
    void setupSettingsPage();
    void showStatus(const QString& msg);
    void saveDecks();
    void loadDecks();

    WordEntry lookupWord(const QString& word);
    void filterMissingWords();
    void showRandomGreeting();

    Sidebar* m_sidebar;
    QStackedWidget* m_stack;

    // 首页
    QWidget* m_homePage;
    SearchBar* m_homeSearchBar;
    QLabel* m_notFoundHint;
    QLabel* m_greetingLabel;

    // 查询页面
    QWidget* m_searchPage;
    QLabel* m_backendWarning;
    FlashCard* m_flashCard;
    WordGraphView* m_graphView;

    // 其他面板
    FavoritesPanel* m_favoritesPanel;
    RecitePanel* m_recitePanel;
    ClozePanel* m_clozePanel;
    StatisticsPanel* m_statsPanel;
    SettingsPanel* m_settingsPanel;

    QString m_currentWord;
    bool m_backendReady = false;

    // 搜索会话跟踪（用于收藏分组）
    QStringList m_sessionWords;
    QString m_sessionDeckName;
    QMap<QString, QStringList> m_decks;  // 卡组名 → 单词列表

    // 搜索历史（后退导航）
    QStringList m_searchHistory;
    bool m_isBackNavigation = false;
    QPushButton* m_backBtn = nullptr;

    // 加载页面
    LoadingWidget* m_loadingWidget = nullptr;

    // 完型 AI 生成
    QStringList m_clozeWords;
    QVector<WordEntry> m_clozeEntries;
    bool m_clozeGenerating = false;

    // 主题相关
    QWidget* m_searchLeftPanel = nullptr;
    QWidget* m_searchGraphContainer = nullptr;
    QSplitter* m_searchSplitter = nullptr;
};

#endif
