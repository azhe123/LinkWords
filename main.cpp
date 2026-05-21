#include <QCoreApplication>
#include <QDebug>
#include "BackendManager.h"

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    // 1. 初始化
    if (!BackendManager::instance().init("merged_wordnet.json")) {
        qDebug() << "词库加载失败";
        return -1;
    }

    // 2. 测试查单词
    qDebug() << "\n========== 查单词 ==========";
    WordEntry entry = BackendManager::instance().lookupWord("apple");
    qDebug() << "单词:" << entry.word;
    qDebug() << "中文:" << entry.meaning;
    qDebug() << "近义词:" << entry.synonyms;

    // 3. 测试收藏
    qDebug() << "\n========== 收藏 ==========";
    BackendManager::instance().addFavorite("apple");
    BackendManager::instance().addFavorite("banana");
    qDebug() << "收藏列表:" << BackendManager::instance().getFavorites();

    // 4. 测试导出
    qDebug() << "\n========== 导出 ==========";
    bool success = BackendManager::instance().exportFavoritesToAnki("anki_export.csv");
    if (success) {
        qDebug() << "导出成功！";
    } else {
        qDebug() << "导出失败！";
    }

    qDebug() << "\n测试完成！";
    return 0;
}