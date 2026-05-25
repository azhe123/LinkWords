#ifndef STATISTICSPANEL_H
#define STATISTICSPANEL_H

#include <QWidget>

// ============================================
// 学习统计面板 - 预留接口，等待后端+数据可视化同学实现
// ============================================

struct StudyRecord {
    QString date;       // 日期
    int totalWords;     // 总单词数
    int correctCount;   // 正确数
    double accuracy;    // 正确率 0~1
    double avgTime;     // 平均耗时（秒）
};

class StatisticsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit StatisticsPanel(QWidget* parent = nullptr);

    // === 预留接口（后端同学实现）===
    QVector<StudyRecord> getStudyStats(int days = 30);   // 获取学习记录

    // === 预留接口（数据可视化同学实现）===
    void renderChart(const QVector<StudyRecord>& records);  // 渲染折线图
    void renderAccuracyChart();  // 正确率折线图
    void renderTimeChart();      // 耗时折线图

    // 更新显示
    void refresh();

private:
    QWidget* m_chartContainer;  // 图表容器
    // TODO: 集成 QCustomPlot / QtCharts
};

#endif // STATISTICSPANEL_H
