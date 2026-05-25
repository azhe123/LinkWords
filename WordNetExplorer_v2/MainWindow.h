#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>
#include "Sidebar.h"
#include "SearchBar.h"
#include "FlashCard.h"
#include "WordGraphView.h"
#include "FavoritesPanel.h"
#include "StatisticsPanel.h"
#include "RecitePanel.h"
#include "PracticePanel.h"
#include "SettingsPanel.h"
#include "WordEntry.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onSidebarPageChanged(SidebarPage page);
    void onSearch(const QString& word);
    void onWordClicked(const QString& word);
    void onFavoriteClicked(bool isFav);
    void onApiKeySet(const QString& key);

private:
    void setupSearchPage();
    void setupFavoritesPage();
    void setupStatisticsPage();
    void setupRecitePage();
    void setupPracticePage();
    void setupSettingsPage();

    WordEntry mockQuery(const QString& word);

    Sidebar* m_sidebar;
    QStackedWidget* m_stack;

    // 查询页面
    QWidget* m_searchPage;
    SearchBar* m_searchBar;
    FlashCard* m_flashCard;
    WordGraphView* m_graphView;
    QLabel* m_synLabel;
    QLabel* m_antLabel;
    QLabel* m_formLabel;

    // 其他页面
    FavoritesPanel* m_favoritesPanel;
    StatisticsPanel* m_statisticsPanel;
    RecitePanel* m_recitePanel;
    PracticePanel* m_practicePanel;
    SettingsPanel* m_settingsPanel;

    QMap<QString, WordEntry> m_mockDict;
    QString m_currentWord;
};

#endif // MAINWINDOW_H
