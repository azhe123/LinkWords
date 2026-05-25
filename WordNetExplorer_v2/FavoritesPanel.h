#ifndef FAVORITESPANEL_H
#define FAVORITESPANEL_H

#include <QWidget>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include "WordEntry.h"

// ============================================
// 收藏卡组面板 - 以卡片形式展示卡组，每个卡组有操作按钮
// ============================================

class DeckCard : public QFrame
{
    Q_OBJECT

public:
    explicit DeckCard(const QString& deckName, int wordCount, QWidget* parent = nullptr);

signals:
    void studyClicked();     // 点击背诵按钮
    void practiceClicked();  // 点击练习按钮
    void statsClicked();     // 点击统计按钮
    void exportClicked();    // 点击导出Anki按钮

private:
    QString m_deckName;
    int m_wordCount;
};

class FavoritesPanel : public QWidget
{
    Q_OBJECT

public:
    explicit FavoritesPanel(QWidget* parent = nullptr);

    // 预留接口（后端同学实现）
    void addToFavorites(const WordEntry& entry);
    void removeFromFavorites(const QString& word);
    QVector<WordEntry> getFavorites();
    bool isFavorite(const QString& word);
    void exportToAnki();

signals:
    void wordSelected(const QString& word);
    void startStudy(const QString& deckName);     // 开始背诵信号
    void startPractice(const QString& deckName);  // 开始练习信号
    void viewStats(const QString& deckName);      // 查看统计信号

private slots:
    void onDeckStudy(const QString& deckName);
    void onDeckPractice(const QString& deckName);
    void onDeckStats(const QString& deckName);
    void onDeckExport(const QString& deckName);
    void createNewDeck();

private:
    void setupUI();
    void addDeckCard(const QString& name, int count);

    QVBoxLayout* m_decksLayout;
    QWidget* m_decksContainer;
    QPushButton* m_createBtn;
    // TODO: 连接后端数据库
};

#endif // FAVORITESPANEL_H
