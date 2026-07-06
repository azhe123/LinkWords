#include "BackendManager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

BackendManager& BackendManager::instance()
{
    static BackendManager inst;
    return inst;
}

void BackendManager::init(const QString &wordNetFilePath)
{
    // 连接信号转发
    connect(&m_graph, &WordNetGraph::progressUpdated,
            this, &BackendManager::loadingProgress);
    connect(&m_graph, &WordNetGraph::loadFinished,
            this, &BackendManager::wordNetLoaded, Qt::SingleShotConnection);

    m_graph.startAsyncLoad(wordNetFilePath);
}

WordEntry BackendManager::lookupWord(const QString &word)
{
    WordEntry entry = m_graph.getWordEntry(word);
    // 从 FavoriteManager 同步收藏状态
    entry.isFavorite = FavoriteManager::instance().isFavorite(word);
    return entry;
}

bool BackendManager::wordExists(const QString &word)
{
    return m_graph.containsWord(word);
}

QList<GraphRelation> BackendManager::getGraphRelated(const QString &word, int maxCount)
{
    return m_graph.getGraphRelated(word, maxCount);
}

void BackendManager::addFavorite(const QString &word)
{
    FavoriteManager::instance().addFavorite(word);
}

void BackendManager::removeFavorite(const QString &word)
{
    FavoriteManager::instance().removeFavorite(word);
}

bool BackendManager::isFavorite(const QString &word)
{
    return FavoriteManager::instance().isFavorite(word);
}

QStringList BackendManager::getFavorites()
{
    return FavoriteManager::instance().getFavorites();
}

int BackendManager::wordCount() const
{
    return m_graph.getAllWords().size();
}
