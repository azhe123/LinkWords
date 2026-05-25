#include "StatisticsPanel.h"
#include <QVBoxLayout>
#include <QLabel>

StatisticsPanel::StatisticsPanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f1535; border-radius: 16px; border: 1px dashed #ff00ff; margin: 20px;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* icon = new QLabel("📊", this);
    icon->setStyleSheet("font-size: 48px; background: transparent; border: none;");
    icon->setAlignment(Qt::AlignCenter);
    layout->addWidget(icon);

    QLabel* title = new QLabel("学习统计", this);
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #ff00ff; background: transparent; border: none;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel* hint = new QLabel("预留接口:\ngetStudyStats()\nrenderChart()", this);
    hint->setStyleSheet("font-size: 12px; color: #4a5568; background: transparent; border: none;");
    hint->setAlignment(Qt::AlignCenter);
    layout->addWidget(hint);

    m_chartContainer = new QWidget(this);
    m_chartContainer->setStyleSheet("background: #0a0e27; border: 1px solid #1a237e; border-radius: 8px; min-height: 300px;");
    m_chartContainer->setMaximumWidth(600);
    layout->addWidget(m_chartContainer, 0, Qt::AlignHCenter);
}

QVector<StudyRecord> StatisticsPanel::getStudyStats(int days)
{
    Q_UNUSED(days)
    // TODO: 后端实现
    return QVector<StudyRecord>();
}

void StatisticsPanel::renderChart(const QVector<StudyRecord>& records)
{
    Q_UNUSED(records)
    // TODO: 数据可视化同学实现
}

void StatisticsPanel::renderAccuracyChart()
{
    // TODO: 实现
}

void StatisticsPanel::renderTimeChart()
{
    // TODO: 实现
}

void StatisticsPanel::refresh()
{
    // TODO: 刷新显示
}
