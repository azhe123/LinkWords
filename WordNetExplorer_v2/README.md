# WordNet Explorer - 单词网络延伸查询系统

## 项目结构（前端部分）

```
WordNetExplorer/
├── CMakeLists.txt / WordNetExplorer.pro
├── main.cpp
├── WordEntry.h              # 单词数据结构（与后端约定）
├── Sidebar.h/.cpp           # 左侧图标导航栏
├── FlashCard.h/.cpp         # 翻转单词卡片
├── WordGraphView.h/.cpp      # 关联网络图
├── GraphNode.h/.cpp          # 网络图节点
├── GraphEdge.h/.cpp          # 网络图连线
├── SearchBar.h/.cpp          # 顶部搜索栏
├── MainWindow.h/.cpp         # 主窗口（整合所有组件）
├── FavoritesPanel.h          # 收藏夹面板（预留接口）
├── StatisticsPanel.h         # 统计图表面板（预留接口）
└── RecitePanel.h             # 背诵面板（预留接口）
```

## 数据结构约定（前后端共享）

```cpp
struct WordEntry {
    QString word;           // 单词
    QString meaning;        // 中文释义
    QString phonetic;       // 音标
    QStringList synonyms;   // 近义词列表
    QStringList antonyms;   // 反义词列表
    QStringList related;    // 形近词/关联词
    QString example;        // 例句
    bool isFavorite;        // 是否收藏
};
```

## 预留接口清单

### 1. 收藏功能（FavoritesPanel）
```cpp
void addToFavorites(const WordEntry& entry);      // 添加收藏
void removeFromFavorites(const QString& word);    // 取消收藏
QVector<WordEntry> getFavorites();                // 获取列表
bool isFavorite(const QString& word);             // 检查状态
void exportToAnki();                              // 导出 Anki 卡组
```

### 2. 学习统计（StatisticsPanel）
```cpp
struct StudyRecord {
    QString date;       // 日期
    int totalWords;
    int correctCount;
    double accuracy;    // 正确率
    double avgTime;     // 平均耗时
};

QVector<StudyRecord> getStudyStats(int days);      // 后端提供数据
void renderChart(const QVector<StudyRecord>&);     // 可视化同学绘制
```

### 3. 背诵功能（RecitePanel）
```cpp
void startRecite(const QVector<WordEntry>& deck);  // 开始背诵
void recordAnswer(bool correct, double timeSpent); // 记录答题
```

## 界面布局

```
┌────┬─────────────────────────────────────────────┐
│ W  │  [搜索框                    ] [查询按钮]       │
│Word│──────────────────────────────────────────────│
│Net │  ┌─────────────┐  ┌──────────────────────┐  │
│────│  │   单词卡片   │  │                      │  │
│ 🔍 │  │  ┌───────┐  │  │     关联网络图        │  │
│查询│  │  │ happy │  │  │                      │  │
│────│  │  │/hæpi/ │  │  │    ● happy           │  │
│ ⭐ │  │  │ 点击  │  │  │   /|\                │  │
│收藏│  │  │ 翻转  │  │  │  ● ● ●               │  │
│────│  │  └───────┘  │  │  近义 反义 形近        │  │
│ 📊 │  │  音标/词性   │  │                      │  │
│统计│  │  例句...    │  │                      │  │
│────│  └─────────────┘  └──────────────────────┘  │
│ 📖 │                                              │
│背诵│  状态栏: 已查询: happy - 找到 8 个关联词        │
│────│                                              │
│ ⚙  │  [右侧预留: 收藏夹 | 学习统计图表]            │
│设置│                                              │
└────┴─────────────────────────────────────────────┘
```

## 编译运行

```bash
mkdir build && cd build
cmake ..
cmake --build .
./WordNetExplorer
```

## 功能说明

### 已实现
- ✅ 左侧图标侧边栏（5个功能入口）
- ✅ 搜索查询 + 回车快捷
- ✅ 单词卡片翻转动画（点击翻转，正面单词/背面释义）
- ✅ 卡片收藏按钮（右上角星标）
- ✅ 关联网络图（力导向布局）
- ✅ 点击关联词切换查询

### 预留待实现
- ⏳ 收藏夹数据持久化（后端）
- ⏳ Anki 卡组导出（后端）
- ⏳ 学习统计折线图（数据可视化同学）
- ⏳ 背诵界面（前后端协作）
