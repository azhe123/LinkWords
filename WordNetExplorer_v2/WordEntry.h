#ifndef WORDENTRY_H
#define WORDENTRY_H

#include <QString>
#include <QStringList>

// 这个 struct 用来存放一个单词的所有信息
struct WordEntry {
    QString word;           // 单词本身，比如 "apple"
    QString meaning;        // 中文释义，比如 "苹果"
    QString phonetic;       // 音标，比如 "/ˈæpəl/"
    QStringList synonyms;   // 近义词列表，比如 ["fruit", "pome"]
    QStringList antonyms;   // 反义词列表
    QStringList related;    // 形近词/关联词
    QString example;        // 例句，比如 "I eat an apple."

    bool isFavorite = false;  // 是否收藏（前端维护，后端同步）
};

#endif // WORDENTRY_H
