#ifndef FAVORITEMANAGER_H
#define FAVORITEMANAGER_H

#include <QString>
#include <QStringList>

class FavoriteManager {
public:
    static FavoriteManager& instance();
    void addFavorite(const QString &word);
    void removeFavorite(const QString &word);
    bool isFavorite(const QString &word);
    QStringList getFavorites();
    void clearFavorites();

private:
    FavoriteManager();
    ~FavoriteManager() = default;
    FavoriteManager(const FavoriteManager&) = delete;
    FavoriteManager& operator=(const FavoriteManager&) = delete;

    QStringList m_favorites;
    void saveToFile();
    void loadFromFile();
};

#endif
