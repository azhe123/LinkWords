#ifndef WORDENTRY_H
#define WORDENTRY_H

#include <QString>
#include <QStringList>

struct WordEntry {
    QString word;           // 单词
    QString meaning;        // 中文释义
    QString gloss;          // 英文释义
    QStringList synonyms;   // 近义词列表
    QStringList antonyms;   // 反义词列表
    QStringList confusables; // 形近词列表（编辑距离 ≤ 2）

    WordEntry() {}  //构造函数
    WordEntry(const QString &w) : word(w) {}  //复制构造函数
};


#endif // WORDENTRY_H
