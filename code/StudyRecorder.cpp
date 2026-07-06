#include "StudyRecorder.h"
#include <QFile>
#include <QFileInfo>
#include <QDataStream>
#include <QDebug>
#include <QDir>
#include <QCoreApplication>
#include <QMap>
#include <algorithm>

StudyRecorder& StudyRecorder::instance()
{
    static StudyRecorder inst;
    return inst;
}

StudyRecorder::StudyRecorder()
{
    loadFromFile();
}

void StudyRecorder::recordAnswer(const QString &word, bool correct, double timeSpentSec)
{
    StudyEntry entry;
    entry.word = word.toLower();
    entry.correct = correct;
    entry.timeSpent = timeSpentSec;
    entry.timestamp = QDateTime::currentDateTime();
    m_records.append(entry);
    saveToFile();
}

QVector<StudyRecord> StudyRecorder::getRecentStats(int days)
{
    QVector<StudyRecord> result;
    QDateTime cutoff = QDateTime::currentDateTime().addDays(-days);

    // 按天分组统计
    QMap<QString, QPair<int, int>> dailyStats; // date -> (total, correct)

    for (const auto &entry : m_records) {
        if (entry.timestamp < cutoff) continue;
        QString dateKey = entry.timestamp.toString("yyyy-MM-dd");
        dailyStats[dateKey].first++;
        if (entry.correct) dailyStats[dateKey].second++;
    }

    // 生成最近 N 天的记录（即使没有数据也填充空记录）
    for (int i = days - 1; i >= 0; --i) {
        QDateTime day = QDateTime::currentDateTime().addDays(-i);
        QString dateKey = day.toString("yyyy-MM-dd");

        StudyRecord rec;
        rec.date = dateKey;

        if (dailyStats.contains(dateKey)) {
            rec.totalWords = dailyStats[dateKey].first;
            rec.correctCount = dailyStats[dateKey].second;
            rec.accuracy = rec.totalWords > 0
                ? 100.0 * rec.correctCount / rec.totalWords : 0.0;
        }

        result.append(rec);
    }

    return result;
}

QVector<StudyRecord> StudyRecorder::getRecentStats(int days, const QStringList &filterWords)
{
    QVector<StudyRecord> result;
    QDateTime cutoff = QDateTime::currentDateTime().addDays(-days);
    QSet<QString> wordSet(filterWords.begin(), filterWords.end());

    QMap<QString, QPair<int, int>> dailyStats;

    for (const auto &entry : m_records) {
        if (entry.timestamp < cutoff) continue;
        if (!wordSet.contains(entry.word)) continue;
        QString dateKey = entry.timestamp.toString("yyyy-MM-dd");
        dailyStats[dateKey].first++;
        if (entry.correct) dailyStats[dateKey].second++;
    }

    for (int i = days - 1; i >= 0; --i) {
        QDateTime day = QDateTime::currentDateTime().addDays(-i);
        QString dateKey = day.toString("yyyy-MM-dd");

        StudyRecord rec;
        rec.date = dateKey;

        if (dailyStats.contains(dateKey)) {
            rec.totalWords = dailyStats[dateKey].first;
            rec.correctCount = dailyStats[dateKey].second;
            rec.accuracy = rec.totalWords > 0
                ? 100.0 * rec.correctCount / rec.totalWords : 0.0;
        }

        result.append(rec);
    }

    return result;
}

int StudyRecorder::getStudyCount(const QString &word) const
{
    QString lower = word.toLower();
    int count = 0;
    for (const auto &entry : m_records) {
        if (entry.word == lower) count++;
    }
    return count;
}

QList<QPointF> StudyRecorder::getAccuracyDataPoints(int days)
{
    QList<QPointF> points;
    auto stats = getRecentStats(days);

    for (int i = 0; i < stats.size(); ++i) {
        const auto &rec = stats[i];
        if (rec.totalWords > 0) {
            points.append(QPointF(i + 1, rec.accuracy));
        }
    }

    return points;
}

void StudyRecorder::clearRecords()
{
    m_records.clear();
    saveToFile();
}

void StudyRecorder::saveToFile()
{
    QString dir = QCoreApplication::applicationDirPath() + "/data";
    QDir().mkpath(dir);
    QString path = dir + "/study_records.dat";

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) {
        qDebug() << "[StudyRecorder] 无法保存记录";
        return;
    }

    QDataStream out(&file);
    out << qint32(m_records.size());
    for (const auto &entry : m_records) {
        out << entry.word << entry.correct << entry.timeSpent << entry.timestamp;
    }
    file.close();
}

void StudyRecorder::loadFromFile()
{
    QString path = QCoreApplication::applicationDirPath() + "/data/study_records.dat";

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly))
        return;

    QDataStream in(&file);
    qint32 size;
    in >> size;
    m_records.reserve(size);
    for (int i = 0; i < size; ++i) {
        StudyEntry entry;
        in >> entry.word >> entry.correct >> entry.timeSpent >> entry.timestamp;
        m_records.append(entry);
    }
    file.close();
}
