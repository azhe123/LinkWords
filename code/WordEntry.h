#ifndef WORDENTRY_H
#define WORDENTRY_H

#include <QString>
#include <QStringList>

// ============================================================
// 统一单词数据结构 - 合并前端(WordNetExplorer_v2)和后端(LinkWords-ruby-backend)定义
// ============================================================
struct WordEntry {
    QString word;              // 单词本身
    QString meaning;           // 中文释义
    QString gloss;             // 英文释义
    QString phonetic;          // 音标
    QStringList synonyms;      // 近义词列表
    QStringList antonyms;      // 反义词列表
    QStringList confusables;   // 形近词列表（编辑距离 ≤ 2）
    QString example;           // 例句
    bool isFavorite = false;   // 是否收藏

    WordEntry() = default;

    WordEntry(const QString &w) : word(w) {}
};

// 学习记录结构
struct StudyRecord {
    QString date;              // 日期
    int totalWords = 0;        // 总单词数
    int correctCount = 0;      // 正确数
    double accuracy = 0.0;     // 正确率 0.0~100.0
    double avgTime = 0.0;      // 平均耗时（秒）

    StudyRecord() = default;

    StudyRecord(const QString &d, int total, int correct, double acc, double time)
        : date(d), totalWords(total), correctCount(correct), accuracy(acc), avgTime(time) {}
};

// 关联词类型（用于图谱颜色分类）
struct GraphRelation {
    QString word;
    int distance = 0;
    int type = 0; // 0=Synonym, 1=Antonym, 2=Confusable, 3=Semantic
};

#endif // WORDENTRY_H
