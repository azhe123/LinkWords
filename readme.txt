/*
 * 后端接口说明
 * 
 * 文件位置：
 * 将 merged_wordnet.json 放在程序运行目录（.exe 所在文件夹，或在 Qt Creator 中运行时放在项目根目录）
 * 
 * 初始化（程序启动时执行一次）：
 */
#include "BackendManager.h"
BackendManager::instance().init("merged_wordnet.json");

/*
 * 查询单词：
 */
WordEntry entry = BackendManager::instance().lookupWord("apple");
entry.word        // "apple"
entry.meaning     // "苹果"（中文释义）
entry.gloss       // "a sweet red fruit"（英文释义）
entry.synonyms    // ["fruit", "pome"]（近义词列表）
entry.antonyms    // []（反义词列表）
entry.confusables // ["app", "aple"]（形近词列表）

/*
 * 获取关联词（画图用）：
 * 参数：单词，最多返回数量（默认25）
 * 返回 QList<QPair<QString, int>>，每个元素是 (单词, 距离)
 * 距离越小，表示与中心词越相关
 * 
 * 距离含义：
 * 0   = 近义词、反义词、很形近的词
 * 1   = 较近的语义关联词、较形近的词
 * 2,3 = 更远的语义关联词
 */
auto related = BackendManager::instance().getGraphRelated("apple", 25);

/*
 * 收藏功能：
 */
BackendManager::instance().addFavorite("apple");      // 添加收藏
BackendManager::instance().removeFavorite("apple");   // 移除收藏
bool fav = BackendManager::instance().isFavorite("apple");  // 判断是否已收藏
QStringList favorites = BackendManager::instance().getFavorites(); // 获取所有收藏
BackendManager::instance().clearFavorites();          // 清空收藏

/*
 * 导出 Anki：
 */
BackendManager::instance().exportFavoritesToAnki("anki_export.csv");  // 导出收藏
QStringList words = {"apple", "banana"};
BackendManager::instance().exportWordsToAnki("my_words.csv", words);  // 导出指定单词

/*
 * 其他辅助函数：
 */
bool exists = BackendManager::instance().wordExists("apple");  // 判断单词是否在词库中
int dist = BackendManager::instance().getSemanticDistance("apple", "fruit");  // 语义距离