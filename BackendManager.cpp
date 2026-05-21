#include "BackendManager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

BackendManager& BackendManager::instance()  //构造唯一实例
{
    static BackendManager inst;
    return inst;
}

//初始化，加载词库文件
bool BackendManager::init(const QString &wordNetFilePath)
{
    if (!m_graph.loadFromFile(wordNetFilePath)) {
        qDebug() << "词库加载失败";
        return false;
    }
    qDebug() << "BackendManager 初始化成功";
    return true;
}

//查询功能
//输入单词返回Entry
WordEntry BackendManager::lookupWord(const QString &word)
{
    return m_graph.getWordEntry(word);
}

//输入单词返回是否存在
bool BackendManager::wordExists(const QString &word)
{
    return m_graph.containsWord(word);
}

//计算两个单词的语义距离
int BackendManager::getSemanticDistance(const QString &word1, const QString &word2)
{
    return m_graph.semanticDistance(word1, word2);
}

//计算两个单词的语义，形近，综合关联词
QList<QPair<QString, int>> BackendManager::getSemanticRelated(const QString &word, int maxDistance)
{
    return m_graph.getSemanticRelated(word, maxDistance);
}

QList<QPair<QString, int>> BackendManager::getConfusableRelated(const QString &word)
{
    return m_graph.getConfusableRelated(word);
}

QList<QPair<QString, int>> BackendManager::getGraphRelated(const QString &word, int maxCount)
{
    return m_graph.getGraphRelated(word, maxCount);
}

//收藏功能
//添加收藏
void BackendManager::addFavorite(const QString &word)
{
    FavoriteManager::instance().addFavorite(word);
}

//移除收藏
void BackendManager::removeFavorite(const QString &word)
{
    FavoriteManager::instance().removeFavorite(word);
}

//判断是否收藏
bool BackendManager::isFavorite(const QString &word)
{
    return FavoriteManager::instance().isFavorite(word);
}

//获取收藏列表
QStringList BackendManager::getFavorites()
{
    return FavoriteManager::instance().getFavorites();
}

//清除收藏列表
void BackendManager::clearFavorites()
{
    FavoriteManager::instance().clearFavorites();
}

//Anki 导出（包含
bool BackendManager::exportWordsToAnki(const QString &filePath, const QStringList &words)
{
    if (words.isEmpty()) {
        qDebug() << "没有单词可导出";
        return false;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "无法创建文件:" << filePath;
        return false;
    }

    QTextStream out(&file);
    out << "\xEF\xBB\xBF";  // UTF-8 BOM
    out << "单词,中文释义,英文释义,近义词,反义词,形近词\n";

    for (const QString &word : words) {
        WordEntry entry = lookupWord(word);
        out << word << ","
            << entry.meaning << ","
            << entry.gloss << ","
            << entry.synonyms.join(";") << ","
            << entry.antonyms.join(";") << ","
            << entry.confusables.join(";") << "\n";
    }

    file.close();
    qDebug() << "导出成功:" << filePath << "共" << words.size() << "个单词";
    return true;
}

bool BackendManager::exportFavoritesToAnki(const QString &filePath)
{
    return exportWordsToAnki(filePath, getFavorites());
}