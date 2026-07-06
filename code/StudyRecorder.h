#ifndef STUDYRECORDER_H
#define STUDYRECORDER_H

#include <QObject>
#include <QVector>
#include <QString>
#include <QDateTime>
#include <QPointF>
#include "WordEntry.h"

class StudyRecorder : public QObject
{
    Q_OBJECT

public:
    static StudyRecorder& instance();

    // 记录一次答题结果
    void recordAnswer(const QString &word, bool correct, double timeSpentSec);

    // 获取最近 N 天的学习统计
    QVector<StudyRecord> getRecentStats(int days = 7);

    // 获取最近 N 天内特定词表的统计（per-deck 使用）
    QVector<StudyRecord> getRecentStats(int days, const QStringList &filterWords);

    // 获取单个单词的学习次数
    int getStudyCount(const QString &word) const;

    // 获取正确率数据点（用于图表）
    QList<QPointF> getAccuracyDataPoints(int days = 7);

    // 清空所有记录
    void clearRecords();

private:
    StudyRecorder();
    ~StudyRecorder() = default;
    StudyRecorder(const StudyRecorder&) = delete;
    StudyRecorder& operator=(const StudyRecorder&) = delete;

    struct StudyEntry {
        QString word;
        bool correct;
        double timeSpent;
        QDateTime timestamp;
    };

    QVector<StudyEntry> m_records;
    void saveToFile();
    void loadFromFile();
};

#endif
