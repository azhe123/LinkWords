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

    // 初始化（开始异步加载词库）
    void init(const QString &wordNetFilePath);

    // ========== 查询功能 ==========
    WordEntry lookupWord(const QString &word);
    bool wordExists(const QString &word);

    // ========== 关联词（画图用）==========
    QList<GraphRelation> getGraphRelated(const QString &word, int maxCount = 25);

    // ========== 收藏功能 ==========
    void addFavorite(const QString &word);
    void removeFavorite(const QString &word);
    bool isFavorite(const QString &word);
    QStringList getFavorites();
    // ========== 词库信息 ==========
    int wordCount() const;

signals:
    void wordNetLoaded(bool success);
    void loadingProgress(int current, int total);

private:
    BackendManager() = default;
    BackendManager(const BackendManager&) = delete;
    BackendManager& operator=(const BackendManager&) = delete;

    WordNetGraph m_graph;
};

#endif
