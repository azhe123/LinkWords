#include "FavoriteManager.h"
#include <QFile>
#include <QFileInfo>
#include <QTextStream>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QCoreApplication>

FavoriteManager& FavoriteManager::instance()
{
    static FavoriteManager inst;
    return inst;
}

FavoriteManager::FavoriteManager()
{
    loadFromFile();
}

void FavoriteManager::addFavorite(const QString &word)
{
    if (m_favorites.contains(word)) return;
    m_favorites.append(word);
    saveToFile();
    qDebug() << "[收藏] 添加成功:" << word;
}

void FavoriteManager::removeFavorite(const QString &word)
{
    m_favorites.removeAll(word);
    saveToFile();
    qDebug() << "[收藏] 移除成功:" << word;
}

bool FavoriteManager::isFavorite(const QString &word)
{
    return m_favorites.contains(word);
}

QStringList FavoriteManager::getFavorites()
{
    return m_favorites;
}

void FavoriteManager::clearFavorites()
{
    m_favorites.clear();
    saveToFile();
    qDebug() << "[收藏] 已清空";
}

void FavoriteManager::saveToFile()
{
    QString dir = QCoreApplication::applicationDirPath() + "/data";
    QDir().mkpath(dir);
    QString path = dir + "/favorites.txt";

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "[收藏] 无法保存文件:" << path;
        return;
    }

    QTextStream out(&file);
    for (const QString &word : m_favorites)
        out << word << "\n";
    file.close();
}

void FavoriteManager::loadFromFile()
{
    QString path = QCoreApplication::applicationDirPath() + "/data/favorites.txt";

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;

    QTextStream in(&file);
    m_favorites.clear();
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (!line.isEmpty())
            m_favorites.append(line);
    }
    file.close();
    qDebug() << "[收藏] 加载:" << m_favorites.size() << "个单词";
}
