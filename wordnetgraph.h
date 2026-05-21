#ifndef WORDNETGRAPH_H
#define WORDNETGRAPH_H

#include <QObject>
#include <QHash>
#include <QString>
#include <QStringList>
#include <QVector>
#include "WordEntry.h"

// 图节点：一个 Synset（同义词集合）
struct SynsetNode {
    QString id;                          // 节点 ID
    QString gloss;                       // 英文释义
    QStringList words;                   // 这个集合里的单词列表
    QVector<QPair<QString, QString>> edges;  // 边：(关系符号, 目标节点ID)
};

class WordNetGraph : public QObject {
    Q_OBJECT

public:
    explicit WordNetGraph(QObject *parent = nullptr);

    // 从JSON 文件加载数据
    bool loadFromFile(const QString &filePath);

    // 查词
    WordEntry getWordEntry(const QString &word);

    //计算语义距离
    int semanticDistance(const QString &word1, const QString &word2);

    //查找关联词
    QList<QPair<QString, int>> getSemanticRelated(const QString &word, int maxDistance = 2); //语义关联词
    QList<QPair<QString, int>> getConfusableRelated(const QString &word);  //形近关联词
    QList<QPair<QString, int>> getGraphRelated(const QString &word, int maxCount = 25);  //计算综合关联词


    // 工具函数
    bool containsWord(const QString &word) const;
    QStringList getAllWords() const;

private:
    // 核心数据存储
    QHash<QString, QList<QString>> m_wordToSynsets;  // 单词 → 它所在的 synset ID 列表
    QHash<QString, SynsetNode> m_synsets;            // synset ID → 节点详情
    QHash<QString, WordEntry> m_wordCache;           // 单词缓存

    // 内部函数
    WordEntry buildWordEntry(const QString &word);
    int bidirBFS(const QString &startId, const QString &endId);
};

#endif