# LinkWords —— 单词关联学习系统 大作业报告

> **小组成员：** 白云霄、尹琢言、赵子卿  
> **完成日期：** 2026 年 7 月

---

## 一、程序功能介绍

LinkWords 是一款基于 Qt 6 框架开发的单词关联学习系统，通过可视化词义网络、智能例句生成和交互式练习，帮助英语学习者高效掌握单词及其关联关系。核心理念是"以关联促记忆"——展示近义、反义、形近及语义关联，构建立体的知识网络。

### 核心功能

1. **单词查询**：输入单词后从 WordNet 词库检索释义、音标等信息，以精美卡片展示，支持 3D 翻转。
2. **关联词网络图**：以力导向图布局展示关联词，颜色区分类型（近义蓝/反义黄/形近绿/语义紫），点击节点跳转查询。
3. **AI 例句生成**：集成 DeepSeek API 一键生成生活化英文例句及翻译，可用于完形填空。
4. **收藏与卡组管理**：星标收藏自动分组为卡组，支持多选、拖拽合并、右键置顶/删除。
5. **背诵模式**：翻转卡片式背诵，认识移除、不认识后续重现，结果自动记录。
6. **完形填空**：基于例句生成填空练习，分页浏览，即时批改反馈。
7. **学习统计**：近 7 天正确率折线图，学习概览卡片。
8. **异步加载**：89 MB 词库异步分批加载，实时进度反馈。

### 技术栈

C++17、Qt 6（Core、Widgets、Network、Charts）、DeepSeek Chat API、CMake/qmake、Windows MinGW。

---

## 二、项目各模块与类设计细节

系统遵循模块化、单一职责原则，分为数据模型层、后端引擎层、前端 UI 层，通过 Qt 信号-槽机制解耦通信。

### 数据模型层

- **WordEntry**：核心数据结构，聚合单词的释义、音标、近/反/形近词列表、例句及收藏状态。
- **StudyRecord**：学习记录（日期、总单词数、正确数、正确率、平均耗时）。
- **GraphRelation**：关联词描述（单词、语义距离、关系类型）。
- **SynsetNode**：WordNet 同义词集节点，含 ID、释义、单词列表及指针边。

### 后端引擎层

- **BackendManager**（单例）：封装 WordNetGraph 和 FavoriteManager，提供统一查询、收藏接口，转发异步加载信号。
- **WordNetGraph**：从 JSON 异步分批加载词库（QTimer 分片，每批 500 词/50 ms）。双向 BFS 搜索同义词集间最短语义路径（深度 ≤ 10）。Levenshtein 编辑距离 + 长度索引定位形近词（距离 ≤ 2）。
- **FavoriteManager**（单例）：收藏数据文本存储在 `data/favorites.txt`。
- **StudyRecorder**（单例）：学习记录二进制存储在 `data/study_records.dat`，按天聚合统计。
- **AIEngine**（单例）：DeepSeek Chat API 调用，Base64 加密密钥存储在 `data/settings.ini`，支持单/批量例句生成。
- **EditDistance**：Levenshtein 距离静态方法。

### 前端 UI 层

- **MainWindow**：主控制器，管理 7 个页面切换、搜索会话追踪、卡组 JSON 持久化。
- **Sidebar**：固定 70 px 导航栏。**SearchBar**：输入框 + 搜索按钮。
- **FlashCard**：自定义 QWidget，收敛动画（四方向汇聚）和 3D 翻转。正面显示单词与星标，背面展示释义、例句和 AI 按钮。
- **WordGraphView**（QGraphicsView）：圆环布局，边优先动画。点击节点缩放平移后跳转查询。
- **GraphNode**：圆形节点，类型决定颜色与半径。**GraphEdge**：贝塞尔曲线，颜色粗细随关联强度变化。
- **FavoritesPanel**：卡片网格布局，支持多选、拖拽合并、右键菜单。
- **RecitePanel**：双缓冲无闪烁翻转。
- **ClozePanel**：分页填空（每页 5 题），不区分大小写校验。
- **StatisticsPanel**（Qt Charts）：正确率折线图 + 概览卡片。
- **SettingsPanel**：可折叠分栏，API Key 密码输入。**LoadingWidget**：启动加载页。
- **Theme**：集中管理深色主题配色。

---

## 三、小组成员分工情况

### 白云霄 —— 前端图形交互与动画系统

- WordGraphView 布局算法与边优先入场动画
- FlashCard 3D 翻转动画和单词收敛动画
- GraphNode/GraphEdge 绘制与交互
- RecitePanel 无闪烁双缓冲翻转技术
- 统一深色主题与全局 QSS 样式

### 尹琢言 —— 后端架构与数据管理系统

- WordNetGraph 异步分批加载与双向 BFS 语义距离计算
- Levenshtein 编辑距离与形近词查找
- FavoriteManager、StudyRecorder 数据持久化，MainWindow 卡组管理器
- 搜索会话追踪与自动分组卡组逻辑

### 赵子卿 —— AI 集成与数据可视化

- DeepSeek API 接入（单例句/批量生成）
- API Key 加密存储与管理界面
- ClozePanel 完形填空练习系统
- Qt Charts 正确率折线图和概览卡片
- SettingsPanel 折叠交互和 LoadingWidget 加载页

### 说明

- 原计划中的 **Anki 卡组导出** 功能在最终代码中 **未实现**
- 赵子卿原分工中的"关联度算法优化"实际由尹琢言完成（WordNetGraph 语义距离）
- MainWindow 与 Sidebar 在集成阶段共同完成

---

## 四、项目总结与反思

### 项目成果

1. **功能闭环完整**：覆盖"查词 → 理解 → 收藏 → 复习 → 测试 → 反思"全流程。
2. **交互体验精致**：大量 QPropertyAnimation 动画（卡片翻转、边优先扩散、文字收敛）。
3. **架构清晰**：单例管理器 + 信号-槽通信 + 统一数据结构，便于扩展。
4. **性能优化**：89 MB 词库异步分批加载、长度索引加速编辑距离、双向 BFS 剪枝。

### 挑战与解决

1. **大 JSON 加载**：QTimer 分片 + 时间片控制（500 词/50 ms），避免主线程销毁大对象。
2. **卡片翻转闪烁**：双缓冲方案——正面截图、离屏渲染背面、覆盖层动画切换。
3. **三段代码整合**：统一 WordEntry 数据结构，通过 BackendManager 桥接前后端。

### 待改进之处

- Anki 卡组导出功能未实现，缺乏与记忆工具的对接
- 语义关联仅用 BFS 距离，未引入词向量或 LLM 语义理解
- 用户数据仅本地存储，缺少云同步
- 缺少单元测试和集成测试
- 目前仅支持英语查询

### 心得体会

本次大作业中，三位成员深入实践了模块整合、接口统一、信号-槽通信等软件工程方法；大量使用 Qt 6 高级特性（QGraphicsView、QPropertyAnimation、QCharts 等）提升了 C++ GUI 编程能力；通过 WordNet 图遍历和编辑距离算法初步掌握了计算语言学基础。团队通过 Git 版本控制和合并冲突处理积累了真实的协作开发经验。

LinkWords 完整实现了从单词查询到深度学习的全流程，是一款兼具实用性和学习价值的英语词汇学习工具。
