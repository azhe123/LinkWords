#include "WordNetGraph.h"
#include "EditDistance.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QQueue>
#include <QTimer>
#include <QElapsedTimer>
#include <QDebug>
#include <algorithm>

WordNetGraph::WordNetGraph(QObject *parent) : QObject(parent) {}

// ============================================================
// 从 JSON 文件加载 WordNet 词库（异步分批）
// ============================================================
void WordNetGraph::startAsyncLoad(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "[WordNetGraph] 无法打开文件:" << filePath;
        emit loadFinished(false);
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        qDebug() << "[WordNetGraph] JSON 解析失败";
        emit loadFinished(false);
        return;
    }

    // 清空之前的数据
    m_wordToSynsets.clear();
    m_synsets.clear();
    m_wordCache.clear();
    m_wordsByLength.clear();

    m_batchRoot = doc.object();
    m_batchWords = m_batchRoot.keys();
    m_batchIndex = 0;

    qDebug() << "[WordNetGraph] JSON 解析完成，开始分批处理，共" << m_batchWords.size() << "个单词";

    // 通过 QTimer 分批次处理，每批之间让事件循环正常运转
    QTimer::singleShot(0, this, &WordNetGraph::processNextBatch);
}

void WordNetGraph::processNextBatch()
{
    constexpr int BATCH_COUNT = 500;       // 最多处理 500 个单词
    constexpr int BATCH_TIMEOUT_MS = 50;   // 或最多占用 50ms，哪个先到就让出
    int processed = 0;
    int end = qMin(m_batchIndex + BATCH_COUNT, m_batchWords.size());

    QElapsedTimer timer;
    timer.start();

    // ---- 处理一批单词 ----
    for (; m_batchIndex < end; ++m_batchIndex) {
        // 每处理完一个单词就检查是否超时（防止某个单词的指针/同义词数组极大导致卡死）
        if (processed > 0 && timer.elapsed() >= BATCH_TIMEOUT_MS)
            break;

        ++processed;
        const QString &word = m_batchWords[m_batchIndex];
        QJsonObject wordObj = m_batchRoot[word].toObject();

        // 解析 synset_ids
        QList<QString> synsetIds;
        if (wordObj.contains("synset_ids") && wordObj["synset_ids"].isArray()) {
            QJsonArray arr = wordObj["synset_ids"].toArray();
            for (const QJsonValue &v : arr)
                synsetIds.append(v.toString());
        }
        m_wordToSynsets[word] = synsetIds;

        // 构建 WordEntry 缓存
        WordEntry entry;
        entry.word = word;
        entry.meaning = wordObj["meaning"].toString();
        entry.gloss = wordObj["gloss"].toString();

        if (wordObj.contains("synonyms") && wordObj["synonyms"].isArray()) {
            QJsonArray arr = wordObj["synonyms"].toArray();
            for (const QJsonValue &v : arr)
                entry.synonyms.append(v.toString());
        }

        if (wordObj.contains("antonyms") && wordObj["antonyms"].isArray()) {
            QJsonArray arr = wordObj["antonyms"].toArray();
            for (const QJsonValue &v : arr)
                entry.antonyms.append(v.toString());
        }

        m_wordCache[word] = entry;
        m_wordsByLength[word.length()].append(word);

        // 填入图结构
        for (const QString &sid : synsetIds) {
            if (!m_synsets.contains(sid)) {
                SynsetNode node;
                node.id = sid;
                node.gloss = entry.gloss;
                m_synsets[sid] = node;
            }
            m_synsets[sid].words.append(word);

            if (wordObj.contains("pointers") && wordObj["pointers"].isArray()) {
                QJsonArray ptrArr = wordObj["pointers"].toArray();
                for (const QJsonValue &pv : ptrArr) {
                    QJsonObject pobj = pv.toObject();
                    QString symbol = pobj["symbol"].toString();
                    QString target = pobj["target"].toString();
                    m_synsets[sid].edges.append({symbol, target});
                }
            }
        }
    }

    // 报告进度
    emit progressUpdated(m_batchIndex, m_batchWords.size());

    // 还有未处理的单词？继续下一批；否则加载完成
    if (m_batchIndex < m_batchWords.size()) {
        QTimer::singleShot(0, this, &WordNetGraph::processNextBatch);
    } else {
        qDebug() << "[WordNetGraph] 加载完成: 单词数 =" << m_wordToSynsets.size()
                 << ", Synset 数 =" << m_synsets.size();
        m_batchWords.clear();
        // 注意：不释放 m_batchRoot (89MB QJsonObject)，避免在主线程销毁导致 UI 卡死。
        // 下次调用 startAsyncLoad 时 m_batchRoot 会被自动覆盖，旧数据自然清理。
        emit loadFinished(true);
    }
}

// ============================================================
// 查询单词 - 自动添加形近词
// ============================================================
WordEntry WordNetGraph::getWordEntry(const QString &word)
{
    QString normalizedWord = word.toLower();
    WordEntry entry;
    if (m_wordCache.contains(normalizedWord)) {
        entry = m_wordCache[normalizedWord];
    } else {
        entry.word = normalizedWord;
    }

    // 从同义词集推导近义词/反义词
    if (m_wordToSynsets.contains(normalizedWord)) {
        QSet<QString> synSet;
        // 先填入 JSON 中直接保存的反义词（多数词库的 antonym 存在此字段中）
        QSet<QString> antSet(entry.antonyms.begin(), entry.antonyms.end());
        for (const QString &sid : m_wordToSynsets[normalizedWord]) {
            if (!m_synsets.contains(sid)) continue;
            // 同义：同一 synset 中的其他单词
            for (const QString &w : m_synsets[sid].words) {
                if (w != normalizedWord)
                    synSet.insert(w);
            }
            // 反义：通过 "!" 指针连接的目标 synset 中的单词
            for (const auto &edge : m_synsets[sid].edges) {
                if (edge.first == "!" && m_synsets.contains(edge.second)) {
                    for (const QString &w : m_synsets[edge.second].words) {
                        if (w != normalizedWord)
                            antSet.insert(w);
                    }
                }
            }
        }
        entry.synonyms = synSet.values();
        entry.antonyms = antSet.values();
    }

    // 形近词（编辑距离，最多2个）
    entry.confusables.clear();
    auto confList = getConfusableRelated(normalizedWord);
    for (const auto &p : confList)
        entry.confusables.append(p.first);

    return entry;
}

bool WordNetGraph::containsWord(const QString &word) const
{
    return m_wordCache.contains(word.toLower());
}

QStringList WordNetGraph::getAllWords() const
{
    return m_wordCache.keys();
}

// ============================================================
// 双向 BFS 计算语义距离
// ============================================================
int WordNetGraph::bidirBFS(const QString &startId, const QString &endId)
{
    if (startId == endId) return 0;
    if (!m_synsets.contains(startId) || !m_synsets.contains(endId)) return -1;

    QHash<QString, int> distFromStart, distFromEnd;
    QQueue<QString> queueStart, queueEnd;

    distFromStart[startId] = 0;
    distFromEnd[endId] = 0;
    queueStart.enqueue(startId);
    queueEnd.enqueue(endId);

    const int MAX_DEPTH = 10;

    while (!queueStart.isEmpty() && !queueEnd.isEmpty()) {
        if (!queueStart.isEmpty()) {
            QString current = queueStart.dequeue();
            int dist = distFromStart[current];
            if (dist > MAX_DEPTH) break;

            for (const auto &edge : m_synsets[current].edges) {
                QString neighbor = edge.second;
                if (!m_synsets.contains(neighbor)) continue;
                if (!distFromStart.contains(neighbor)) {
                    distFromStart[neighbor] = dist + 1;
                    queueStart.enqueue(neighbor);
                    if (distFromEnd.contains(neighbor))
                        return dist + 1 + distFromEnd[neighbor];
                }
            }
        }

        if (!queueEnd.isEmpty()) {
            QString current = queueEnd.dequeue();
            int dist = distFromEnd[current];
            if (dist > MAX_DEPTH) break;

            for (const auto &edge : m_synsets[current].edges) {
                QString neighbor = edge.second;
                if (!m_synsets.contains(neighbor)) continue;
                if (!distFromEnd.contains(neighbor)) {
                    distFromEnd[neighbor] = dist + 1;
                    queueEnd.enqueue(neighbor);
                    if (distFromStart.contains(neighbor))
                        return dist + 1 + distFromStart[neighbor];
                }
            }
        }
    }

    return -1;
}

int WordNetGraph::semanticDistance(const QString &word1, const QString &word2)
{
    QString norm1 = word1.toLower();
    QString norm2 = word2.toLower();
    if (norm1 == norm2) return 0;
    if (!m_wordToSynsets.contains(norm1) || !m_wordToSynsets.contains(norm2)) return -1;

    const QList<QString> &synsets1 = m_wordToSynsets[norm1];
    const QList<QString> &synsets2 = m_wordToSynsets[norm2];

    int minDist = -1;
    for (const QString &id1 : synsets1) {
        for (const QString &id2 : synsets2) {
            int dist = bidirBFS(id1, id2);
            if (dist >= 0 && (minDist < 0 || dist < minDist))
                minDist = dist;
        }
    }
    return minDist;
}

// ============================================================
// 获取关联词
// ============================================================
QList<QPair<QString, int>> WordNetGraph::getSemanticRelated(const QString &word, int maxDistance)
{
    QList<QPair<QString, int>> result;
    QSet<QString> seen;
    QString normWord = word.toLower();
    if (!m_wordToSynsets.contains(normWord)) return result;

    // 从该词的 synset 出发，沿边 BFS 收集可达的 synset，再取其包含的单词
    QQueue<QPair<QString, int>> queue;   // (synset_id, distance)
    QSet<QString> visitedSynsets;

    for (const QString &sid : m_wordToSynsets[normWord]) {
        visitedSynsets.insert(sid);
        queue.enqueue({sid, 0});
    }

    while (!queue.isEmpty()) {
        auto [currentSid, dist] = queue.dequeue();
        if (dist >= maxDistance) continue;

        if (!m_synsets.contains(currentSid)) continue;

        // 此 synset 下的所有单词都是当前距离的候选
        for (const QString &w : m_synsets[currentSid].words) {
            if (w != normWord && !seen.contains(w)) {
                seen.insert(w);
                result.append({w, dist + 1});
            }
        }

        // 沿边继续 BFS
        for (const auto &edge : m_synsets[currentSid].edges) {
            if (!visitedSynsets.contains(edge.second)) {
                visitedSynsets.insert(edge.second);
                queue.enqueue({edge.second, dist + 1});
            }
        }
    }

    std::sort(result.begin(), result.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second < b.second;
              });
    return result;
}

QList<QPair<QString, int>> WordNetGraph::getConfusableRelated(const QString &word)
{
    QList<QPair<QString, int>> result;
    QString normWord = word.toLower();
    int wordLen = normWord.length();

    // 编辑距离 ≤ 2 的单词长度差必然 ≤ 2，按长度索引快速缩小范围
    for (int len = wordLen - 2; len <= wordLen + 2; ++len) {
        if (!m_wordsByLength.contains(len)) continue;
        for (const QString &candidate : m_wordsByLength[len]) {
            if (candidate == normWord) continue;
            int dist = EditDistance::compute(normWord, candidate);
            if (dist <= 2) {
                int mappedDist = (dist == 1) ? 0 : 1;
                result.append({candidate, mappedDist});
                if (result.size() >= 2) break;
            }
        }
        if (result.size() >= 2) break;
    }

    std::sort(result.begin(), result.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second < b.second;
              });
    return result;
}

QList<GraphRelation> WordNetGraph::getGraphRelated(const QString &word, int maxCount)
{
    QList<GraphRelation> result;
    QSet<QString> seen;
    WordEntry entry = getWordEntry(word);

    // 1. 近义词
    int synonymCount = 0;
    for (const QString &syn : entry.synonyms) {
        if (!seen.contains(syn)) {
            seen.insert(syn);
            result.append({syn, 0, 0});
            synonymCount++;
            if (synonymCount >= 10) break;
        }
    }

    // 2. 反义词
    int antonymCount = 0;
    for (const QString &ant : entry.antonyms) {
        if (!seen.contains(ant)) {
            seen.insert(ant);
            result.append({ant, 0, 1});
            antonymCount++;
            if (antonymCount >= 5) break;
        }
    }

    // 3. 形近词
    int confusableCount = 0;
    auto confusables = getConfusableRelated(word);
    for (const auto &p : confusables) {
        if (!seen.contains(p.first)) {
            seen.insert(p.first);
            result.append({p.first, p.second, 2});
            confusableCount++;
            if (confusableCount >= 2) break;
        }
    }

    // 4. 其他语义关联词
    int semanticCount = 0;
    auto semantic = getSemanticRelated(word, 3);
    for (const auto &p : semantic) {
        if (p.second == 0) continue;
        if (!seen.contains(p.first)) {
            seen.insert(p.first);
            result.append({p.first, p.second, 3});
            semanticCount++;
            if (semanticCount >= 10) break;
        }
    }

    std::sort(result.begin(), result.end(),
              [](const GraphRelation &a, const GraphRelation &b) {
                  return a.distance < b.distance;
              });

    if (result.size() > maxCount)
        result = result.mid(0, maxCount);

    return result;
}
