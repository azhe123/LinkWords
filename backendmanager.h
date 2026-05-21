#ifndef BACKENDMANAGER_H
#define BACKENDMANAGER_H

#include <QObject>
#include <QList>
#include <QPair>
#include "WordNetGraph.h"
#include "WordEntry.h"
#include "FavoriteManager.h"

class BackendManager : public QObject {
    Q_OBJECT

public:
    static BackendManager& instance();

    // 初始化（加载词库）
    bool init(const QString &wordNetFilePath);

    // ========== 查询功能 ==========
    WordEntry lookupWord(const QString &word);
    bool wordExists(const QString &word);

    // ========== 语义距离 ==========
    int getSemanticDistance(const QString &word1, const QString &word2);

    // ========== 关联词（画图用）==========
    QList<QPair<QString, int>> getSemanticRelated(const QString &word, int maxDistance = 2);
    QList<QPair<QString, int>> getConfusableRelated(const QString &word);
    QList<QPair<QString, int>> getGraphRelated(const QString &word, int maxCount = 25);

    // ========== 收藏功能 ==========
    void addFavorite(const QString &word);
    void removeFavorite(const QString &word);
    bool isFavorite(const QString &word);
    QStringList getFavorites();
    void clearFavorites();

    // ========== Anki 导出 ==========
    bool exportFavoritesToAnki(const QString &filePath);
    bool exportWordsToAnki(const QString &filePath, const QStringList &words);

private:
    BackendManager() = default;
    WordNetGraph m_graph;
};

#endif
