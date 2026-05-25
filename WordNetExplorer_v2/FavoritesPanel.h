#ifndef FAVORITESPANEL_H
#define FAVORITESPANEL_H

#include <QWidget>
#include <QListWidget>
#include "WordEntry.h"

// ============================================
// 收藏夹面板 - 预留接口，等待后端实现
// ============================================

class FavoritesPanel : public QWidget
{
    Q_OBJECT

public:
    explicit FavoritesPanel(QWidget* parent = nullptr);

    // === 预留接口（后端同学实现）===
    void addToFavorites(const WordEntry& entry);      // 添加收藏
    void removeFromFavorites(const QString& word);    // 取消收藏
    QVector<WordEntry> getFavorites();                // 获取收藏列表
    bool isFavorite(const QString& word);             // 检查是否已收藏

    // 导出 Anki 卡组（调用后端接口）
    void exportToAnki();

signals:
    void wordSelected(const QString& word);  // 点击收藏单词时发出

private:
    QListWidget* m_listWidget;
    // TODO: 连接后端数据库 / 文件存储
};

#endif // FAVORITESPANEL_H
