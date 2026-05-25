#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsTextItem>
#include <QGraphicsEllipseItem>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneHoverEvent>
#include <QRectF>
#include <QCursor>
#include <QObject>
#include <QVector>
#include <QStringList>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

// ===================================================
// 💡 核心数据结构：存放一个单词的完整关联数据
// ===================================================
struct WordEntry {
    QString word;         // 单词本身 (例如: "scintillate")
    QString meaning;      // 中文释义 (例如: "v. 发出闪烁的光芒")
    QString phonetic;     // 国际音标 (例如: "/ˈsɪntɪleɪt/")
    QStringList synonyms; // 近义词列表
    QStringList antonyms; // 反义词列表
    QStringList related;  // 形近词/相关词
    QString example;      // AI 原创或内置例句
};

// ===================================================
// 💡 自定义图形项：支持悬停变色动效与安全信号机制的单词气泡
// ===================================================
class WordBubble : public QObject, public QGraphicsEllipseItem {
    Q_OBJECT
public:
    WordBubble(double x, double y, int width, int height)
        : QGraphicsEllipseItem(x - width/2.0, y - height/2.0, width, height)
    {
        setCursor(Qt::PointingHandCursor);
        setAcceptHoverEvents(true); // 必须开启，否则无法触发 hover 事件
    }

signals:
    // 核心安全信号：点击后通知主窗口，避免自杀式重绘导致闪退
    void bubbleClicked(QString word);

protected:
    // 鼠标移入：变深色、边框加粗
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override {
        QPen hoverPen(QColor(41, 128, 185), 2);
        QBrush hoverBrush(QColor(235, 245, 251));
        setPen(hoverPen);
        setBrush(hoverBrush);
        QGraphicsEllipseItem::hoverEnterEvent(event);
    }

    // 鼠标移出：恢复原状
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override {
        setPen(QPen(QColor(133, 193, 233), 1));
        setBrush(QBrush(QColor(250, 252, 254)));
        QGraphicsEllipseItem::hoverLeaveEvent(event);
    }

    // 鼠标点击
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override {
        if (event->button() == Qt::LeftButton) {
            QString myWord = this->data(0).toString();
            if (!myWord.isEmpty()) {
                emit bubbleClicked(myWord);
            }
        }
        QGraphicsEllipseItem::mousePressEvent(event);
    }
};

// ===================================================
// 💡 主窗口类：统筹管理三大页面的核心前端交互
// ===================================================
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    // 第一页：单词星系网络安全重绘函数（金蝉脱壳算法）
    void drawNetwork(QString centerWord);

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene; // 维护当前正在显示的场景指针

    // -----------------------------------------------
    // 🗂️ 第二页：卡组背诵的数据状态
    // -----------------------------------------------
    QVector<WordEntry> m_reviewList; // 要背诵的词库卡组
    int m_currentReviewIndex = 0;    // 当前背到第几个词
    bool m_isFlipped = false;        // 当前卡片是否翻开显示了释义

    void initReviewData();           // 初始化模拟背诵数据
    void updateCardDisplay();        // 刷新卡片正面反面的显示

    // -----------------------------------------------
    // 🤖 第三页：AI 场景辨析的数据状态
    // -----------------------------------------------
    QString m_correctAnswer;         // 当前挑战题目的正确答案
    void initAiQuiz();               // 初始化模拟 AI 填空题
};

#endif // MAINWINDOW_H