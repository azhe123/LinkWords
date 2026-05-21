#ifndef FAVORITEMANAGER_H
#define FAVORITEMANAGER_H

#include <QString>
#include <QStringList>

class FavoriteManager {
public:
    static FavoriteManager& instance();

    void addFavorite(const QString &word);      // 添加收藏
    void removeFavorite(const QString &word);   // 移除收藏
    bool isFavorite(const QString &word);       // 是否已收藏
    QStringList getFavorites();                 // 获取所有收藏
    void clearFavorites();                      // 清空收藏

private:
    FavoriteManager();  // 私有构造函数，禁止外部创建
    QStringList m_favorites;
    void saveToFile();    // 保存到硬盘
    void loadFromFile();  // 从硬盘加载
};

#endif