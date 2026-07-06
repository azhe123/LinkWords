#ifndef WORDNETGRAPH_H
#define WORDNETGRAPH_H

#include <QObject>
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QSet>
#include <QJsonObject>
#include "WordEntry.h"

struct SynsetNode {
    QString id;
    QString gloss;
    QStringList words;
    QVector<QPair<QString, QString>> edges;
};

class WordNetGraph : public QObject {
    Q_OBJECT

public:
    explicit WordNetGraph(QObject *parent = nullptr);

    // 异步分批加载（大文件用，不阻塞 UI）
    void startAsyncLoad(const QString &filePath);

    WordEntry getWordEntry(const QString &word);
    int semanticDistance(const QString &word1, const QString &word2);
    QList<QPair<QString, int>> getSemanticRelated(const QString &word, int maxDistance = 2);
    QList<QPair<QString, int>> getConfusableRelated(const QString &word);
    QList<GraphRelation> getGraphRelated(const QString &word, int maxCount = 25);
    bool containsWord(const QString &word) const;
    QStringList getAllWords() const;

signals:
    void progressUpdated(int current, int total);
    void loadFinished(bool success);

private slots:
    void processNextBatch();

private:
    QHash<QString, QList<QString>> m_wordToSynsets;
    QHash<QString, SynsetNode> m_synsets;
    QHash<QString, WordEntry> m_wordCache;
    QHash<int, QStringList> m_wordsByLength;   // 按长度索引，加速形近词查找

    // 分批加载状态
    QStringList m_batchWords;
    QJsonObject m_batchRoot;
    int m_batchIndex = 0;

    WordEntry buildWordEntry(const QString &word);
    int bidirBFS(const QString &startId, const QString &endId);
};

#endif
