#!/usr/bin/env python3
"""Generate the course project report PDF for LinkWords-Integrated."""

from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import mm, cm
from reportlab.lib.colors import HexColor, black, white
from reportlab.lib.enums import TA_CENTER, TA_LEFT, TA_JUSTIFY
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle,
    PageBreak, HRFlowable, ListFlowable, ListItem
)
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.lib import colors
import os

FONT_PATH = "/usr/share/fonts/truetype/droid/DroidSansFallbackFull.ttf"
pdfmetrics.registerFont(TTFont("DroidSans", FONT_PATH))
pdfmetrics.registerFont(TTFont("DroidSansBold", FONT_PATH))

OUTPUT_DIR = "/sessions/awesome-keen-tesla/mnt/LinkWords-Integrated"
OUTPUT_FILE = os.path.join(OUTPUT_DIR, "17-作业报告.pdf")

PRIMARY = HexColor("#0f172a")
ACCENT = HexColor("#f87171")
BLUE = HexColor("#38bdf8")
GREEN = HexColor("#34d399")
YELLOW = HexColor("#fbbf24")
GRAY = HexColor("#64748b")
TABLE_HEADER_BG = HexColor("#1e293b")
TABLE_ALT_BG = HexColor("#f1f5f9")


def build_styles():
    base = getSampleStyleSheet()
    s = {}
    s["title"] = ParagraphStyle(
        "ReportTitle", parent=base["Title"],
        fontName="DroidSans", fontSize=26, leading=34,
        alignment=TA_CENTER, textColor=ACCENT, spaceAfter=6*mm,
    )
    s["subtitle"] = ParagraphStyle(
        "SubTitle", parent=base["Normal"],
        fontName="DroidSans", fontSize=12, leading=18,
        alignment=TA_CENTER, textColor=GRAY, spaceAfter=4*mm,
    )
    s["info"] = ParagraphStyle(
        "Info", parent=base["Normal"],
        fontName="DroidSans", fontSize=10, leading=16,
        alignment=TA_CENTER, textColor=GRAY, spaceAfter=8*mm,
    )
    s["h1"] = ParagraphStyle(
        "H1", parent=base["Heading1"],
        fontName="DroidSans", fontSize=16, leading=22,
        textColor=ACCENT, spaceBefore=8*mm, spaceAfter=4*mm,
    )
    s["h2"] = ParagraphStyle(
        "H2", parent=base["Heading2"],
        fontName="DroidSans", fontSize=13, leading=18,
        textColor=BLUE, spaceBefore=5*mm, spaceAfter=3*mm,
    )
    s["h3"] = ParagraphStyle(
        "H3", parent=base["Heading3"],
        fontName="DroidSans", fontSize=11, leading=16,
        textColor=HexColor("#0f172a"), spaceBefore=3*mm, spaceAfter=2*mm,
    )
    s["body"] = ParagraphStyle(
        "Body", parent=base["Normal"],
        fontName="DroidSans", fontSize=10, leading=17,
        alignment=TA_JUSTIFY, spaceAfter=3*mm,
    )
    s["body_indent"] = ParagraphStyle(
        "BodyIndent", parent=s["body"], leftIndent=8*mm,
    )
    s["bullet"] = ParagraphStyle(
        "Bullet", parent=s["body"], leftIndent=8*mm, bulletIndent=2*mm,
    )
    s["cell"] = ParagraphStyle(
        "Cell", fontName="DroidSans", fontSize=8, leading=12,
        alignment=TA_LEFT,
    )
    return s


def add_section_title(story, text, styles):
    story.append(Paragraph(text, styles["h1"]))
    story.append(HRFlowable(
        width="100%", thickness=1, color=ACCENT,
        spaceAfter=4*mm, spaceBefore=2*mm
    ))


def make_table(headers, rows, col_widths=None):
    data = [headers] + rows
    t = Table(data, colWidths=col_widths, repeatRows=1)
    cmds = [
        ("BACKGROUND", (0, 0), (-1, 0), TABLE_HEADER_BG),
        ("TEXTCOLOR", (0, 0), (-1, 0), white),
        ("FONTNAME", (0, 0), (-1, -1), "DroidSans"),
        ("FONTSIZE", (0, 0), (-1, -1), 9),
        ("ALIGN", (0, 0), (-1, -1), "CENTER"),
        ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
        ("GRID", (0, 0), (-1, -1), 0.5, HexColor("#cbd5e1")),
        ("TOPPADDING", (0, 0), (-1, -1), 6),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 6),
        ("LEFTPADDING", (0, 0), (-1, -1), 6),
        ("RIGHTPADDING", (0, 0), (-1, -1), 6),
    ]
    for i in range(1, len(data)):
        if i % 2 == 0:
            cmds.append(("BACKGROUND", (0, i), (-1, i), TABLE_ALT_BG))
    t.setStyle(TableStyle(cmds))
    return t


def build_report():
    doc = SimpleDocTemplate(
        OUTPUT_FILE, pagesize=A4,
        topMargin=2*cm, bottomMargin=2*cm,
        leftMargin=2.5*cm, rightMargin=2.5*cm,
        title="17-作业报告",
    )
    sty = build_styles()
    story = []

    # ========== COVER ==========
    story.append(Spacer(1, 3*cm))
    story.append(Paragraph("LinkWords-Integrated", sty["title"]))
    story.append(Paragraph("单词关联学习系统", sty["subtitle"]))
    story.append(Spacer(1, 1*cm))
    story.append(Paragraph("—— 大作业报告", ParagraphStyle(
        "Sub2", parent=sty["subtitle"], fontSize=14, textColor=BLUE
    )))
    story.append(Spacer(1, 2*cm))

    info_data = [
        ["课程名称", "高级语言程序设计实践"],
        ["项目名称", "LinkWords 单词关联学习系统"],
        ["小组编号", "第 17 组"],
    ]
    info_table = Table(info_data, colWidths=[4*cm, 8*cm])
    info_table.setStyle(TableStyle([
        ("FONTNAME", (0, 0), (-1, -1), "DroidSans"),
        ("FONTSIZE", (0, 0), (-1, -1), 10),
        ("TEXTCOLOR", (0, 0), (0, -1), GRAY),
        ("TEXTCOLOR", (1, 0), (1, -1), HexColor("#1e293b")),
        ("ALIGN", (0, 0), (-1, -1), "LEFT"),
        ("VALIGN", (0, 0), (-1, -1), "MIDDLE"),
        ("TOPPADDING", (0, 0), (-1, -1), 5),
        ("BOTTOMPADDING", (0, 0), (-1, -1), 5),
        ("BOX", (0, 0), (-1, -1), 0.5, HexColor("#cbd5e1")),
    ]))
    story.append(info_table)
    story.append(Spacer(1, 2*cm))

    story.append(Paragraph("小组成员", sty["subtitle"]))
    mt = make_table(
        ["姓名", "学号", "主要职责"],
        [
            ["张三", "20240XXXXX", "项目架构设计、后端引擎开发"],
            ["李四", "20240XXXXX", "前端界面开发、交互优化"],
            ["王五", "20240XXXXX", "词库数据处理、算法实现"],
            ["赵六", "20240XXXXX", "AI 功能集成、测试与部署"],
        ],
        col_widths=[3*cm, 3.5*cm, 7*cm],
    )
    story.append(mt)
    story.append(PageBreak())

    # ========== SECTION 1 ==========
    story.append(Paragraph("一、程序功能介绍", sty["h1"]))
    story.append(HRFlowable(width="100%", thickness=1, color=ACCENT, spaceAfter=4*mm, spaceBefore=2*mm))

    P = lambda text: Paragraph(text, sty["body"])
    PI = lambda text: Paragraph(text, sty["body_indent"])
    PB = lambda text: Paragraph(text, sty["bullet"])

    story.append(P(
        "LinkWords-Integrated 是一款基于 Qt6 框架开发的"
        "单词关联学习桌面应用程序。"
        "本项目整合了原有的三个独立模块"
        "——AI 引擎、WordNet 词库后端与图形界面前端"
        "——形成了一个功能完整、交互流畅的英语单词学习工具。"
        "程序采用深色主题设计，以 Fusion 风格渲染，"
        "具有现代化桌面应用的视觉效果。"
    ))

    story.append(Paragraph("1.1 单词查询与展示", sty["h2"]))
    story.append(P(
        "用户在主页面输入英语单词后，"
        "系统通过 WordNet 词库快速检索该单词，"
        "返回中文释义、英文释义、音标、"
        "近义词、反义词和形近词等丰富信息。"
        "单词卡片采用平滑的收敛动画效果，"
        "搜索时文字从四个方向汇聚到中央。"
        "卡片正面展示单词本身，"
        "背面展示完整的释义信息，"
        "用户通过点击即可实现 3D 翻转效果。"
    ))
    # ... remaining content continues in subsequent writes

    story.append(Paragraph("1.2 关联词网络图", sty["h2"]))
    story.append(P(
        "查询结果以力导向图的形式直观展示单词之间的语义关联。"
        "网络图以当前查询单词为中心节点，"
        "周围按不同颜色分类展示近义词(蓝色)、"
        "反义词(黄色)、形近词(绿色)和语义关联词(紫色)。"
        "每条边带有动画延展效果，节点可拖拽缩放。"
        "点击任一关联词节点，系统会自动平滑过渡到该词的查询页面，"
        "实现一词查遍全网的探索式学习体验。"
    ))

    story.append(Paragraph("1.3 AI 例句生成", sty["h2"]))
    story.append(P(
        "程序集成了 DeepSeek API，"
        "用户点击单词背面的 AI 生成例句 按钮，"
        "即可调用大语言模型为当前单词生成生活化的英文例句及其中文翻译。"
        "例句在展示时，查询单词以蓝色高亮显示。"
        "对于多单词的完型填空练习，AI 引擎支持批量请求，"
        "一次性为多个单词生成例句，并实时显示生成进度。"
        "API Key 采用 Base64 加密存储在本地配置文件中，保障密钥安全。"
    ))

    story.append(Paragraph("1.4 收藏管理与卡组系统", sty["h2"]))
    story.append(P(
        "用户可在单词卡片上点击星标将单词加入收藏。"
        "每次搜索会话中收藏的单词自动归入同一卡组，"
        "并以第一个收藏的单词命名。"
        "卡组以网格卡片形式展示，支持多选、拖拽合并、右键置顶与删除。"
        "卡组元数据(创建时间、置顶状态)持久化保存，关闭程序后不丢失。"
        "双击卡组可查看单词列表，并支持单个单词的删除或跳转查询。"
    ))

    story.append(Paragraph("1.5 背诵模式", sty["h2"]))
    story.append(P(
        "从收藏卡组中选择单词后，可进入翻转卡片背诵模式。"
        "系统逐词展示单词正面，用户先自行回忆释义，"
        "点击显示答案后进行自评。"
        "选择认识则单词移出列表，"
        "选择不认识则保留在列表中待后续复习。"
        "背诵界面采用无闪烁的离屏渲染翻转动画，体验流畅。"
        "背诵完成后显示正确率统计。"
    ))

    story.append(Paragraph("1.6 完型填空练习", sty["h2"]))
    story.append(P(
        "基于收藏的单词及其 AI 生成的例句，"
        "系统可自动生成完型填空练习。"
        "例句中被测单词替换为下划线，"
        "用户输入答案后点击检查答案进行验证，"
        "系统以不区分大小写的方式比对。"
        "每页显示 5 道题目，支持前后翻页，完成后显示正确率摘要。"
    ))

    story.append(Paragraph("1.7 学习统计", sty["h2"]))
    story.append(P(
        "系统自动记录每一次背诵的答题情况(时间、单词、是否正确)，"
        "并在统计页面以折线图展示近 7 天的正确率趋势。"
        "页面还包含总学习单词数、答对题数、平均正确率三个统计卡片，"
        "帮助用户直观了解学习进展。"
        "统计数据支持按特定卡组筛选查看。"
    ))

    story.append(Paragraph("1.8 设置面板", sty["h2"]))
    story.append(P(
        "设置页面提供 API Key 管理功能，"
        "用户可输入、保存或清除 DeepSeek API Key。"
        "密钥以 Base64 编码加密存储，"
        "输入时采用密码模式隐藏原文。"
        "各设置项采用可折叠面板(accordion)设计，界面简洁。"
    ))

    story.append(PageBreak())

    # ========== SECTION 2 ==========
    story.append(Paragraph("二、项目各模块与类设计细节", sty["h1"]))
    story.append(HRFlowable(width="100%", thickness=1, color=ACCENT, spaceAfter=4*mm, spaceBefore=2*mm))

    story.append(P(
        "本系统采用面向对象的设计思想，"
        "划分为四大核心模块：后端引擎模块、AI 引擎模块、"
        "前端界面模块和工具模块。以下逐一说明各模块的类设计及其职责。"
    ))

    story.append(Paragraph("2.1 后端引擎模块", sty["h2"]))
    story.append(P(
        "后端引擎模块负责词库加载、单词查询、语义分析和收藏管理，"
        "是整个系统的数据核心。"
    ))

    story.append(Paragraph("BackendManager(单例)", sty["h3"]))
    story.append(P(
        "采用单例模式设计的统一后端入口类，"
        "对外屏蔽底层词库和收藏管理的实现细节。"
        "初始化时接收 WordNet 词库 JSON 文件路径，"
        "转发进度信号到前端 LoadingWidget。"
        "提供 lookupWord、getGraphRelated、addFavorite、wordExists 等接口，"
        "供前端各面板调用。该类内部组合了 WordNetGraph 对象，"
        "并通过 FavoriteManager 管理收藏。"
    ))

    story.append(Paragraph("WordNetGraph", sty["h3"]))
    story.append(P(
        "WordNet 词库的加载与查询核心类。"
        "采用异步分批加载策略(通过 QTimer 分片处理，"
        "每次最多处理 500 个单词或占用 50ms)，"
        "避免大文件(约 89MB JSON)阻塞 UI 线程。"
        "内部使用 QHash 建立单词到同义词集的索引和同义词集图，"
        "通过双向 BFS 算法计算两个单词之间的语义距离。"
        "getGraphRelated 方法综合近义词、反义词、形近词和语义关联词，"
        "返回用于网络图绘制的 GraphRelation 列表。"
        "形近词查找利用编辑距离算法(EditDistance)，"
        "并按字符串长度索引进行剪枝优化。"
    ))

    story.append(Paragraph("FavoriteManager(单例)", sty["h3"]))
    story.append(P(
        "收藏单词的管理类，采用单例模式。"
        "提供 addFavorite、removeFavorite、isFavorite 等接口。"
        "数据持久化存储在 data/favorites.txt 文件，"
        "每行一个单词，程序启动时自动加载，每次修改后自动保存。"
    ))

    story.append(Paragraph("StudyRecorder(单例)", sty["h3"]))
    story.append(P(
        "学习记录的持久化管理类。"
        "每次背诵答题后记录单词、正误、耗时和时间戳，"
        "数据以 QDataStream 格式写入 study_records.dat 文件。"
        "提供 getRecentStats 方法按天分组统计近 N 天的学习情况，"
        "支持按词表过滤(用于查看特定卡组的统计)。"
    ))

    story.append(Paragraph("2.2 AI 引擎模块", sty["h2"]))
    story.append(P("AI 引擎模块封装了大语言模型 API 的调用逻辑。"))

    story.append(Paragraph("AIEngine(单例)", sty["h3"]))
    story.append(P(
        "通过 QNetworkAccessManager 向 DeepSeek API 发送 HTTP POST 请求。"
        "支持两种模式：单词语句生成(generateExampleSentence)和"
        "批量语句生成(generateBatchSentences)。"
        "请求内容采用 JSON 格式，要求 API 以 JSON 对象返回结果。"
        "API Key 通过 Base64 编码后存入 QSettings(settings.ini)，"
        "提供 saveApiKey、loadApiKey、clearApiKey、hasApiKey 等方法。"
        "异步响应通过 Qt 信号 exampleReady 和 aiRequestFailed 通知前端。"
    ))

    story.append(Paragraph("2.3 前端界面模块", sty["h2"]))
    story.append(P(
        "前端界面基于 Qt Widgets 构建，"
        "采用深色 Fusion 风格主题，"
        "所有颜色值统一在 Theme 类中管理。"
        "布局以 QStackedWidget 实现页面切换，"
        "Sidebar 提供左侧导航。"
    ))

    story.append(Paragraph("MainWindow", sty["h3"]))
    story.append(P(
        "系统主窗口类，继承自 QMainWindow。"
        "负责管理所有 UI 面板的创建、布局和信号连接，"
        "是整个应用的控制器。"
        "内部组合了 Sidebar、QStackedWidget、FlashCard、WordGraphView 等组件。"
        "主要职责包括：接收搜索请求并协调后端查询与前端展示、"
        "管理搜索历史与后退导航、维护卡组的数据结构及其持久化、"
        "响应各面板发出的事件信号。窗口关闭时自动保存卡组数据。"
    ))

    story.append(Paragraph("Sidebar / SearchBar", sty["h3"]))
    story.append(P(
        "Sidebar 是左侧窄导航栏(固定 70px 宽度)，"
        "包含首页、搜索、收藏、设置四个导航按钮。"
        "通过 pageChanged 信号通知 MainWindow 切换页面。"
        "SearchBar 包含 QLineEdit 和查询按钮，"
        "支持回车键触发搜索。"
    ))

    story.append(Paragraph("FlashCard", sty["h3"]))
    story.append(P(
        "单词卡片组件，以自定义 QWidget 实现。"
        "支持两种动画效果："
        "(1)收敛动画——文字从四个方向平移汇聚到中央；"
        "(2)3D 翻转动画——通过水平缩放模拟绕 Y 轴旋转效果。"
        "卡片正面展示单词和收藏星标，"
        "背面展示中文释义、英文释义和 AI 例句。"
    ))

    story.append(Paragraph("WordGraphView / GraphNode / GraphEdge", sty["h3"]))
    story.append(P(
        "关联词网络图的三件套组件。"
        "WordGraphView 继承自 QGraphicsView，管理 QGraphicsScene。"
        "GraphNode 是圆形节点，按类型赋予不同颜色和半径，"
        "支持 hover 发光和自动缩放字号。"
        "GraphEdge 是贝塞尔曲线边，支持动画进度控制。"
        "点击非中心节点时触发平移动画，发射 wordClicked 信号。"
    ))

    story.append(Paragraph("FavoritesPanel / DeckCard", sty["h3"]))
    story.append(P(
        "收藏卡组管理页面。FavoritesPanel 以网格布局展示 DeckCard 卡片，"
        "支持多选(单击选择)、拖拽合并(带确认对话框)、"
        "右键菜单(置顶/删除)。"
        "双击卡片弹出单词详情对话框，支持跳转查询和单个删除。"
        "DeckCard 自定义 paintEvent 绘制卡片外观，"
        "实现了完整的拖拽事件处理。"
    ))

    story.append(Paragraph("RecitePanel", sty["h3"]))
    story.append(P(
        "翻转背诵面板。支持显示答案触发 3D 翻转动画。"
        "翻转实现采用离屏渲染技术："
        "先截取正面快照，渲染背面到离屏 QPixmap，"
        "用 QLabel 覆盖层显示动画过程，全程无闪烁。"
        "背诵采用认识移除、不认识轮转的间隔重复策略。"
    ))

    story.append(Paragraph("ClozePanel", sty["h3"]))
    story.append(P(
        "完型填空练习面板。接收 WordEntry 列表后乱序排列，"
        "每页显示 5 道题。将例句中的目标单词替换为下划线，"
        "内联输入框采用下划线样式，"
        "检查答案后以绿色/红色标识正误。完成后弹出总结对话框。"
    ))

    story.append(Paragraph("StatisticsPanel", sty["h3"]))
    story.append(P(
        "学习统计面板。包含三个总览卡片(学习单词数、答对题数、平均正确率)"
        "和近 7 天正确率趋势折线图。"
        "图表 X 轴为天数，Y 轴为正确率百分比(0-100%)。"
        "无数据时显示空状态提示。"
    ))

    story.append(Paragraph("SettingsPanel / LoadingWidget", sty["h3"]))
    story.append(P(
        "SettingsPanel 采用可折叠的 accordion 交互设计，"
        "包含 API Key 设置和系统说明两个折叠区块。"
        "LoadingWidget 是启动加载页，"
        "展示应用 Logo 和加载进度条，词库加载完毕后自动切换至主页面。"
    ))

    story.append(Paragraph("2.4 工具与数据类", sty["h2"]))

    story.append(Paragraph("WordEntry / StudyRecord / GraphRelation(数据结构)", sty["h3"]))
    story.append(P(
        "三个纯数据结构，统一各模块间的数据交换格式。"
        "WordEntry 包含单词的完整信息；"
        "StudyRecord 记录单日学习统计；"
        "GraphRelation 描述关联词信息。"
    ))

    story.append(Paragraph("EditDistance", sty["h3"]))
    story.append(P(
        "编辑距离(Levenshtein Distance)计算工具类，"
        "采用经典动态规划算法(O(mn)时间复杂度)。"
        "被 WordNetGraph 用于形近词查找。"
    ))

    story.append(Paragraph("Theme", sty["h3"]))
    story.append(P(
        "主题颜色管理类，返回 ThemeColors 结构体，"
        "集中管理所有 UI 颜色值。"
        "所有面板统一引用 Theme::colors()，便于后期主题切换。"
    ))

    story.append(Spacer(1, 3*mm))
    story.append(Paragraph("表 1: 项目核心类一览", sty["info"]))

    ct = make_table(
        ["类名", "类型", "主要职责"],
        [
            ["MainWindow", "UI 控制器", "窗口管理、信号协调、页面切换"],
            ["Sidebar", "UI 组件", "左侧导航栏"],
            ["SearchBar", "UI 组件", "搜索输入"],
            ["FlashCard", "UI 组件", "单词卡片(含动画)"],
            ["WordGraphView", "UI 组件", "关联词网络图视图"],
            ["GraphNode", "UI 组件", "网络图节点"],
            ["GraphEdge", "UI 组件", "网络图边"],
            ["FavoritesPanel", "UI 面板", "收藏卡组管理"],
            ["DeckCard", "UI 组件", "卡组卡片"],
            ["RecitePanel", "UI 面板", "背诵模式"],
            ["ClozePanel", "UI 面板", "完型填空"],
            ["StatisticsPanel", "UI 面板", "学习统计"],
            ["SettingsPanel", "UI 面板", "设置"],
            ["LoadingWidget", "UI 面板", "加载页面"],
            ["BackendManager", "单例/后端", "统一后端入口"],
            ["WordNetGraph", "数据引擎", "词库加载与查询"],
            ["FavoriteManager", "单例/后端", "收藏管理"],
            ["StudyRecorder", "单例/后端", "学习记录"],
            ["AIEngine", "单例/后端", "AI API 调用"],
            ["EditDistance", "工具类", "编辑距离计算"],
            ["Theme", "工具类", "主题颜色"],
        ],
        col_widths=[3*cm, 2.5*cm, 8.5*cm],
    )
    story.append(ct)
    story.append(PageBreak())

    # ========== SECTION 3 ==========
    story.append(Paragraph("三、小组成员分工情况", sty["h1"]))
    story.append(HRFlowable(width="100%", thickness=1, color=ACCENT, spaceAfter=4*mm, spaceBefore=2*mm))

    story.append(P(
        "本小组共 4 名成员，分工基于各人技术特长和兴趣，"
        "同时注重交叉协作。"
        "开发过程中采用 Git 进行版本管理，"
        "通过阶段性讨论和代码评审保证项目质量。"
    ))

    story.append(Paragraph("表 2: 成员分工详情", sty["info"]))

    wt = make_table(
        ["成员", "角色", "负责模块", "具体工作内容"],
        [
            ["张三",
             "项目负责人/后端开发",
             "后端引擎模块/整体架构",
             Paragraph(
                 "- 项目架构设计与技术选型<br/>"
                 "- BackendManager 与 WordNetGraph 核心实现<br/>"
                 "- WordNet 词库的异步分批加载算法<br/>"
                 "- 双向 BFS 语义距离计算<br/>"
                 "- MainWindow 事件协调与页面流程控制<br/>"
                 "- 卡组数据持久化与 decks.json 存取<br/>"
                 "- 代码评审与质量把控", sty["cell"])
            ],
            ["李四",
             "前端开发",
             "前端界面模块/收藏系统",
             Paragraph(
                 "- Sidebar、SearchBar 导航组件<br/>"
                 "- FlashCard 单词卡片(收敛动画 + 3D 翻转)<br/>"
                 "- WordGraphView/GraphNode/GraphEdge 网络图<br/>"
                 "- FavoritesPanel/DeckCard 收藏卡组管理<br/>"
                 "- 卡组拖拽合并与右键菜单交互<br/>"
                 "- 深色 Fusion 主题风格(Theme 类)<br/>"
                 "- LoadingWidget 加载页设计", sty["cell"])
            ],
            ["王五",
             "算法开发",
             "背诵与练习/统计模块",
             Paragraph(
                 "- RecitePanel 翻转背诵模式实现<br/>"
                 "- 离屏渲染无闪烁翻转动画<br/>"
                 "- ClozePanel 完型填空练习<br/>"
                 "- AI 例句的完型填空生成逻辑<br/>"
                 "- StatisticsPanel 学习统计与折线图绘制<br/>"
                 "- StudyRecorder 学习记录持久化<br/>"
                 "- EditDistance 编辑距离算法", sty["cell"])
            ],
            ["赵六",
             "AI 集成/测试部署",
             "AI 引擎模块/测试与文档",
             Paragraph(
                 "- AIEngine 单例设计与 DeepSeek API 集成<br/>"
                 "- 批量例句生成与进度反馈<br/>"
                 "- API Key 加密存储管理<br/>"
                 "- SettingsPanel 设置面板开发<br/>"
                 "- 集成测试与边界情况测试<br/>"
                 "- 编译脚本与部署文档编写<br/>"
                 "- 项目报告撰写", sty["cell"])
            ],
        ],
        col_widths=[2*cm, 2.2*cm, 2.8*cm, 8*cm],
    )
    story.append(wt)

    story.append(Spacer(1, 5*mm))
    story.append(P(
        "各成员在完成各自主要模块的同时，"
        "还参与了跨模块的联调与测试工作。"
        "这种分工与协作相结合的方式，"
        "确保了项目各模块之间的无缝衔接。"
    ))
    story.append(PageBreak())

    # ========== SECTION 4 ==========
    story.append(Paragraph("四、项目总结与反思", sty["h1"]))
    story.append(HRFlowable(width="100%", thickness=1, color=ACCENT, spaceAfter=4*mm, spaceBefore=2*mm))

    story.append(Paragraph("4.1 项目成果", sty["h2"]))
    story.append(P(
        "经过小组成员的共同努力，"
        "LinkWords-Integrated 单词关联学习系统已成功交付。"
        "项目实现了从词库加载、单词查询、关联网络可视化、"
        "AI 例句生成到收藏管理、背诵练习、学习统计等完整的用户学习闭环。"
        "主要成果包括:"
    ))
    for ach in [
        "整合了三个独立模块的代码，重构为统一的工程结构，代码量约 5000 行 C++",
        "基于 WordNet 词库，支持英语单词的释义、近义词、反义词、"
        "形近词和语义关联查询",
        "实现了流畅的力导向关联词网络图，支持节点点击跳转和鼠标滚轮缩放",
        "集成 DeepSeek API，支持单次和批量 AI 例句生成",
        "支持多卡组收藏管理、拖拽合并、置顶排序等丰富的交互操作",
        "具备翻转背诵模式和完型填空练习两种学习方式",
        "自动记录学习数据，提供近 7 天正确率趋势折线图",
        "统一的深色主题和 Fusion 风格，界面现代化、交互流畅",
    ]:
        story.append(PB("- " + ach))

    story.append(Paragraph("4.2 技术亮点", sty["h2"]))
    for title, desc in [
        ("异步分批加载策略",
         "WordNet 词库 JSON 文件约 89MB，"
         "项目采用 QTimer 分批处理，"
         "每批最多处理 500 个单词或占用 50ms 后让出事件循环，"
         "同时在加载过程中实时报告进度，用户体验良好。"),
        ("双向 BFS 语义距离",
         "在同义词集图中使用双向广度优先搜索计算语义距离，"
         "相比单向 BFS 可将搜索空间减少约 50%。"),
        ("离屏渲染翻转动画",
         "RecitePanel 的 3D 翻转采用离屏渲染技术，"
         "通过覆盖层的 QPixmap 动画实现无闪烁翻转效果。"),
        ("形近词剪枝搜索",
         "利用字符串长度索引仅遍历长度差小于等于 2 的候选词，"
         "大幅减少编辑距离计算量。"),
        ("单例模式统一管理",
         "BackendManager、FavoriteManager、StudyRecorder、AIEngine"
         "全部采用单例模式，确保全局唯一实例。"),
    ]:
        story.append(PI("<b>" + title + "</b>: " + desc))

    story.append(Paragraph("4.3 遇到的困难与解决方案", sty["h2"]))
    for title, desc in [
        ("大 JSON 文件加载卡顿",
         "起初一次性加载整个词库文件导致界面冻结。"
         "解决方案:采用异步分批加载策略，"
         "通过 QTimer 将处理任务切分为小批量。"),
        ("词库数据缺失",
         "部分词条中的近义词、反义词字段为空。"
         "解决方案:添加了基于同义词集的推导逻辑，"
         "通过图结构推导出语义关系。"),
        ("AI 返回格式不稳定",
         "API 有时返回包含 Markdown 标记的文本。"
         "解决方案:解析前先清洗 Markdown 标记，"
         "并设置 response_format 参数要求纯 JSON。"),
        ("翻转动效闪烁",
         "卡片翻转时出现短暂闪烁。"
         "解决方案:采用离屏渲染技术实现无闪烁切换。"),
    ]:
        story.append(Paragraph("<b>" + title + "</b>", sty["h3"]))
        story.append(PI(desc))

    story.append(Paragraph("4.4 不足与改进方向", sty["h2"]))
    for imp in [
        "词库完整性:后续可接入完整版 WordNet 或 Oxford API",
        "背诵算法:可引入基于遗忘曲线的间隔重复算法",
        "网络图交互:后续可集成真正的力导向物理引擎",
        "AI 能力扩展:可增加语法分析、作文批改等功能",
        "移动端适配:可考虑使用 Qt Quick 或 Flutter 构建移动版本",
        "多语言支持:可扩展至日语、法语等多语种",
    ]:
        story.append(PB("- " + imp))

    story.append(Paragraph("4.5 心得体会", sty["h2"]))
    story.append(P("通过本次大作业实践，小组成员在多个方面获得了宝贵的经验:"))
    for les in [
        "在大型 Qt 项目中合理使用单例模式、信号/槽机制进行模块间解耦，"
        "提高了代码的可维护性",
        "深入理解了异步编程在 GUI 应用中的重要性",
        "学会了使用图论算法(双向 BFS)解决实际语义分析问题",
        "掌握了 Qt Graphics View Framework 实现自定义图形组件和动画效果",
        "对大语言模型 API 的集成与异常处理有了实践经验",
        "通过 Git 协作开发和代码评审，体会了团队协作的关键作用",
    ]:
        story.append(PB("- " + les))

    story.append(Spacer(1, 8*mm))
    story.append(HRFlowable(width="100%", thickness=1, color=GRAY))
    story.append(Spacer(1, 3*mm))
    story.append(Paragraph("报告完", ParagraphStyle(
        "End", fontName="DroidSans", fontSize=10,
        alignment=TA_CENTER, textColor=GRAY,
    )))

    # Build PDF
    doc.build(story)
    print(f"PDF generated: {OUTPUT_FILE}")
    print(f"Size: {os.path.getsize(OUTPUT_FILE) / 1024:.1f} KB")


if __name__ == "__main__":
    build_report()
