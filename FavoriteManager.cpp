#include "FavoriteManager.h"
#include <QFile>
#include <QTextStream>
#include <QDebug>

FavoriteManager& FavoriteManager::instance()
{
    static FavoriteManager inst;
    return inst;
}

//构造函数：
FavoriteManager::FavoriteManager()
{
    loadFromFile();
}

//添加收藏到myfavorites列表中
void FavoriteManager::addFavorite(const QString &word)
{
    if (m_favorites.contains(word)) return;
    m_favorites.append(word);
    saveToFile();
    qDebug() << "收藏成功:" << word;
}

//移除收藏
void FavoriteManager::removeFavorite(const QString &word)
{
    m_favorites.removeAll(word);
    saveToFile();
    qDebug() << "移除收藏:" << word;
}

//判断是否收藏
bool FavoriteManager::isFavorite(const QString &word)
{
    return m_favorites.contains(word);
}

//获取收藏的单词列表
QStringList FavoriteManager::getFavorites()
{
    return m_favorites;
}

//清空收藏
void FavoriteManager::clearFavorites()
{
    m_favorites.clear();
    saveToFile();
    qDebug() << "已清空收藏";
}

//把收藏单词存入本地文件
void FavoriteManager::saveToFile()
{
    QString path = "favorites.txt";
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "无法保存收藏文件:" << path;
        return;
    }

    QTextStream out(&file);
    for (const QString &word : m_favorites) {
        out << word << "\n";
    }
    file.close();
}

//从本地文件加载收藏
void FavoriteManager::loadFromFile()
{
    QString path = "favorites.txt";
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    QTextStream in(&file);
    m_favorites.clear();
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty()) {
            m_favorites.append(line);
        }
    }
    file.close();
    qDebug() << "加载收藏:" << m_favorites.size() << "个单词";
}