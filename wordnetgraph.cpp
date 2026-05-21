#include "WordNetGraph.h"
#include "EditDistance.h"
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QQueue>
#include <QDebug>
#include <algorithm>

WordNetGraph::WordNetGraph(QObject *parent) : QObject(parent) {}

//读取并存储词汇表，并把数据填入图结构
bool WordNetGraph::loadFromFile(const QString &filePath)
{
    //1. 打开文件
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << "无法打开文件:" << filePath;
        return false;
    }

    //2. 读取所有内容
    QByteArray data = file.readAll();
    file.close();

    //3. 解析 JSON
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        qDebug() << "JSON 解析失败";
        return false;
    }

    //4. 获取根对象（即去掉外层大括号后的词表）
    QJsonObject rootObj = doc.object();

    //5. 遍历 JSON 里的每一个单词
    for (auto it = rootObj.begin(); it != rootObj.end(); ++it) {
        QString word = it.key();                    // 单词
        QJsonObject wordObj = it.value().toObject(); // 这个词对应的数据

        //5.1 解析 synset_ids
        //创建m_wordToSynsets[]存储单词所在的节点id列表
        QList<QString> synsetIds;
        if (wordObj.contains("synset_ids") && wordObj["synset_ids"].isArray()) {
            QJsonArray arr = wordObj["synset_ids"].toArray();
            for (const QJsonValue &v : arr) {
                synsetIds.append(v.toString());
            }
        }
        m_wordToSynsets[word] = synsetIds;  // 记录：这个词属于哪些 synset

        //5.2 构建 WordEntry
        //创建m_wordCache[]存储word.entry，其中包含中英文释义，近反义词
        WordEntry entry;
        entry.word = word;
        entry.meaning = wordObj["meaning"].toString();  //存储中文释义
        entry.gloss = wordObj["gloss"].toString();  //存储英文释义

        // 解析近义词数组
        if (wordObj.contains("synonyms") && wordObj["synonyms"].isArray()) {
            QJsonArray arr = wordObj["synonyms"].toArray();
            for (const QJsonValue &v : arr) {
                entry.synonyms.append(v.toString());  //存储近义词
            }
        }

        // 解析反义词数组
        if (wordObj.contains("antonyms") && wordObj["antonyms"].isArray()) {
            QJsonArray arr = wordObj["antonyms"].toArray();
            for (const QJsonValue &v : arr) {
                entry.antonyms.append(v.toString());
            }
        }  //存储反义词

        m_wordCache[word] = entry;  // 缓存起来

        //5.3 把数据填入图结构（synset 节点）
        //节点创建：遍历当前词所属的每个sysnet，如果还未被创建，就创建一个新的SynsetNode（WordNetGraph.h中定义的节点结构）
        //记录它的id，英文释义，将当前单词加入该节点的word列表，并将该节点加入m_synsets表
        //路径创建：每个节点有一个edges数组存储边的集合，边用pair存储关系类型和另一个节点的id

        for (const QString &sid : synsetIds) {
            // 如果这个 synset 还没创建，就先创建一个空的
            if (!m_synsets.contains(sid)) {
                SynsetNode node;
                node.id = sid;
                node.gloss = entry.gloss;
                m_synsets[sid] = node;
            }
            // 把这个单词加入这个 synset 的 words 列表
            m_synsets[sid].words.append(word);

            // 解析 pointers（边）
            if (wordObj.contains("pointers") && wordObj["pointers"].isArray()) {
                QJsonArray ptrArr = wordObj["pointers"].toArray();  //读取pointer数组
                for (const QJsonValue &pv : ptrArr) {
                    QJsonObject pobj = pv.toObject();  //分离symbol和target
                    QString symbol = pobj["symbol"].toString();
                    QString target = pobj["target"].toString();
                    m_synsets[sid].edges.append({symbol, target});
                }
            }
        }
    }

    qDebug() << "加载完成:"
             << "\n  - 单词数:" << m_wordToSynsets.size()
             << "\n  - Synset 数:" << m_synsets.size();

    return true;
}

//查询单词时，向entry中加入confusables，并输出entry
WordEntry WordNetGraph::getWordEntry(const QString &word)
{
    QString normalizedWord = word.toLower();  //转化为小写

    // 从缓存拿基础数据（中文释义、近义词、反义词）
    WordEntry entry;
    if (m_wordCache.contains(normalizedWord)) {
        entry = m_wordCache[normalizedWord];
    } else {
        entry.word = normalizedWord;  //只设置word,其余为空字段
    }

    // 动态添加形近词（编辑距离 ≤ 2）
    for (const QString &candidate : m_wordCache.keys()) {  //遍历每个单词
        if (candidate != normalizedWord && EditDistance::isConfusable(normalizedWord, candidate)) {  //与当前单词不同且isConfusable为true
            entry.confusables.append(candidate);
            if (entry.confusables.size() >= 8) break;  // 最多 8 个
        }
    }

    return entry;
}

//判断单词是否存在
bool WordNetGraph::containsWord(const QString &word) const
{
    return m_wordCache.contains(word.toLower());
}

//返回所有单词的列表
QStringList WordNetGraph::getAllWords() const
{
    return m_wordCache.keys();
}

//双向BFS计算两个词之间的距离
int WordNetGraph::bidirBFS(const QString &startId, const QString &endId)
{
    if (startId == endId) return 0;  //相同单词
    if (!m_synsets.contains(startId) || !m_synsets.contains(endId)) return -1;  //单词不存在

    QHash<QString, int> distFromStart, distFromEnd;  //记录每个节点到起点，终点的距离
    QQueue<QString> queueStart, queueEnd;  //BFS队列

    distFromStart[startId] = 0;
    distFromEnd[endId] = 0;
    queueStart.enqueue(startId);
    queueEnd.enqueue(endId);

    const int MAX_DEPTH = 10;  // 限制深度，避免无限搜索

    while (!queueStart.isEmpty() && !queueEnd.isEmpty()) {
        // 从起点方向扩展一层
        if (!queueStart.isEmpty()) {
            QString current = queueStart.dequeue();  //取出当前节点
            int dist = distFromStart[current];  //当前距离
            if (dist > MAX_DEPTH) break;  //太深了，放弃

            for (const auto &edge : m_synsets[current].edges) {  //遍历所有邻边
                QString neighbor = edge.second;  //读取邻边id
                if (!m_synsets.contains(neighbor)) continue;

                if (!distFromStart.contains(neighbor)) {  //未访问过
                    distFromStart[neighbor] = dist + 1;  //距离=当前距离+1  //*目前是任何类型邻边全部加一，可能要改？
                    queueStart.enqueue(neighbor);  //邻居入队

                    if (distFromEnd.contains(neighbor)) {
                        return dist + 1 + distFromEnd[neighbor];  //两者相遇，返回总距离
                    }
                }
            }
        }

        // 从终点方向扩展一层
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

                    if (distFromStart.contains(neighbor)) {
                        return dist + 1 + distFromStart[neighbor];
                    }
                }
            }
        }
    }

    return -1;  // 没找到路径
}

//计算两个单词之间的语义距离
int WordNetGraph::semanticDistance(const QString &word1, const QString &word2)
{
    QString norm1 = word1.toLower();
    QString norm2 = word2.toLower();

    if (norm1 == norm2) return 0;
    if (!m_wordToSynsets.contains(norm1) || !m_wordToSynsets.contains(norm2)) return -1;

    const QList<QString> &synsets1 = m_wordToSynsets[norm1]; //返回节点列表
    const QList<QString> &synsets2 = m_wordToSynsets[norm2];

    int minDist = -1;
    for (const QString &id1 : synsets1) {
        for (const QString &id2 : synsets2) {
            int dist = bidirBFS(id1, id2);
            if (dist >= 0 && (minDist < 0 || dist < minDist)) {
                minDist = dist;
            }
        }
    } //返回列表间的最短距离
    return minDist;
}

//获取语义关联词
QList<QPair<QString, int>> WordNetGraph::getSemanticRelated(const QString &word, int maxDistance)
{
    QList<QPair<QString, int>> result;
    QString normWord = word.toLower();

    if (!containsWord(normWord)) return result;

    // 遍历所有单词，计算语义距离
    for (const QString &candidate : getAllWords()) {
        if (candidate == normWord) continue;  // 跳过自己

        int dist = semanticDistance(normWord, candidate);
        if (dist > 0 && dist <= maxDistance) {
            result.append({candidate, dist});
        }
    }

    // 按距离排序
    std::sort(result.begin(), result.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second < b.second;
              });


    return result;
}

// 获取形近词（编辑距离 ≤ 2，距离映射：1→5，2→10）
QList<QPair<QString, int>> WordNetGraph::getConfusableRelated(const QString &word)
{
    QList<QPair<QString, int>> result;
    QString normWord = word.toLower();

    for (const QString &candidate : getAllWords()) {
        if (candidate != normWord) {
            int dist = EditDistance::compute(normWord, candidate);
            if (dist <= 2) {
                int mappedDist = (dist == 1) ? 0 : 1;  // 编辑距离1→0，2→1
                result.append({candidate, mappedDist});
            }
        }
    }

    std::sort(result.begin(), result.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second < b.second;
              });

    return result;
}

// 获取综合关联词（语义 + 形近，合并去重）
QList<QPair<QString, int>> WordNetGraph::getGraphRelated(const QString &word, int maxCount)
{
    QList<QPair<QString, int>> result;
    QSet<QString> seen;  //已记录的关联词

    WordEntry entry = getWordEntry(word);

    // 1. 近义词（最多 6 个）
    int synonymCount = 0;
    for (const QString &syn : entry.synonyms) {
        if (!seen.contains(syn)) {
            seen.insert(syn);
            result.append({syn, 0});
            synonymCount++;
            if (synonymCount >= 6) break;
        }
    }

    // 2. 反义词（最多 3 个）
    int antonymCount = 0;
    for (const QString &ant : entry.antonyms) {
        if (!seen.contains(ant)) {
            seen.insert(ant);
            result.append({ant, 0});
            antonymCount++;
            if (antonymCount >= 3) break;
        }
    }

    // 3. 形近词（最多 6 个）
    int confusableCount = 0;
    auto confusables = getConfusableRelated(word);
    for (const auto &p : confusables) {
        if (!seen.contains(p.first)) {
            seen.insert(p.first);
            result.append(p);
            confusableCount++;
            if (confusableCount >= 6) break;
        }
    }

    // 4. 其他语义关联词（最多 10 个，排除距离 0 的）
    int semanticCount = 0;
    auto semantic = getSemanticRelated(word, 3);
    for (const auto &p : semantic) {
        if (p.second == 0) continue;
        if (!seen.contains(p.first)) {
            seen.insert(p.first);
            result.append(p);
            semanticCount++;
            if (semanticCount >= 10) break;
        }
    }

    // 按距离排序
    std::sort(result.begin(), result.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) {
                  return a.second < b.second;
              });

    // 如果总数超过 maxCount，截断
    if (result.size() > maxCount) {
        result = result.mid(0, maxCount);
    }

    return result;
}

