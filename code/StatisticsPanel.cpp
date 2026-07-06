#include "StatisticsPanel.h"
#include "StudyRecorder.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>

StatisticsPanel::StatisticsPanel(QWidget* parent)
    : QWidget(parent), m_chartView(nullptr)
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    QLabel* title = new QLabel("学习统计", this);
    title->setStyleSheet("font-size: 24px; font-weight: bold; color: #38bdf8; border: none;");
    mainLayout->addWidget(title);

    // 总览卡片
    m_summaryContainer = new QWidget(this);
    m_summaryContainer->setStyleSheet("background: transparent;");
    QHBoxLayout* summaryLayout = new QHBoxLayout(m_summaryContainer);
    summaryLayout->setSpacing(20);

    auto createSummaryCard = [this](const QString& title, const QString& color) -> QWidget* {
        QFrame* card = new QFrame(this);
        card->setStyleSheet(QString(R"(
            QFrame {
                background: #1e293b;
                border-radius: 16px;
                border: 1px solid #334155;
                padding: 20px;
                min-width: 150px;
            }
        )"));
        QVBoxLayout* layout = new QVBoxLayout(card);
        layout->setAlignment(Qt::AlignCenter);

        QLabel* valueLabel = new QLabel("0", card);
        valueLabel->setObjectName("value");
        valueLabel->setStyleSheet(QString("font-size: 36px; font-weight: bold; color: %1; border: none;").arg(color));
        valueLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(valueLabel);

        QLabel* titleLabel = new QLabel(title, card);
        titleLabel->setStyleSheet("font-size: 13px; color: #94a3b8; border: none;");
        titleLabel->setAlignment(Qt::AlignCenter);
        layout->addWidget(titleLabel);

        return card;
    };

    summaryLayout->addWidget(createSummaryCard("学习单词数", "#f87171"));
    summaryLayout->addWidget(createSummaryCard("答对题数", "#34d399"));
    summaryLayout->addWidget(createSummaryCard("平均正确率", "#fbbf24"));
    summaryLayout->addStretch();

    mainLayout->addWidget(m_summaryContainer);

    // 图表区域
    m_chartContainer = new QWidget(this);
    m_chartContainer->setStyleSheet("background: #1e293b; border-radius: 16px; border: 1px solid #334155;");
    QVBoxLayout* chartLayout = new QVBoxLayout(m_chartContainer);
    chartLayout->setContentsMargins(20, 20, 20, 20);

    QLabel* chartTitle = new QLabel("近 7 天正确率趋势", this);
    chartTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #e2e8f0; border: none;");
    chartLayout->addWidget(chartTitle);

    m_emptyHint = new QLabel("暂无学习数据\n开始背诵后将在此显示正确率趋势图", this);
    m_emptyHint->setStyleSheet("font-size: 14px; color: #475569; border: none; padding: 60px;");
    m_emptyHint->setAlignment(Qt::AlignCenter);
    chartLayout->addWidget(m_emptyHint);

    mainLayout->addWidget(m_chartContainer, 1);

    // 刷新按钮
    QPushButton* refreshBtn = new QPushButton("刷新数据", this);
    refreshBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #38bdf8;
            border: 1px solid #38bdf8; border-radius: 8px;
            padding: 8px 20px; font-size: 13px;
        }
        QPushButton:hover { background: #38bdf8; color: #0f172a; }
    )");
    connect(refreshBtn, &QPushButton::clicked, this, [this]() { refresh(); });
    mainLayout->addWidget(refreshBtn, 0, Qt::AlignCenter);

    mainLayout->addStretch();
}

void StatisticsPanel::refresh()
{
    refresh(QStringList());
}

void StatisticsPanel::refresh(const QStringList &filterWords)
{
    QVector<StudyRecord> stats;
    if (filterWords.isEmpty()) {
        stats = StudyRecorder::instance().getRecentStats(7);
    } else {
        stats = StudyRecorder::instance().getRecentStats(7, filterWords);
    }

    m_totalWords = 0;
    m_totalCorrect = 0;
    for (const auto& s : stats) {
        m_totalWords += s.totalWords;
        m_totalCorrect += s.correctCount;
    }

    double avgAccuracy = m_totalWords > 0 ? 100.0 * m_totalCorrect / m_totalWords : 0.0;
    drawSummaryCards(m_totalWords, m_totalCorrect, avgAccuracy);

    // Build accuracy data points inline (same as StudyRecorder::getAccuracyDataPoints but with filter)
    QList<QPointF> dataPoints;
    for (int i = 0; i < stats.size(); ++i) {
        const auto &rec = stats[i];
        if (rec.totalWords > 0)
            dataPoints.append(QPointF(i + 1, rec.accuracy));
    }
    onAccuracyDataReady(dataPoints);
}

void StatisticsPanel::drawSummaryCards(int totalWords, int totalCorrect, double avgAccuracy)
{
    // Find the value labels in the summary cards and update them
    auto labels = m_summaryContainer->findChildren<QLabel*>("value");
    if (labels.size() >= 3) {
        labels[0]->setText(QString::number(totalWords));
        labels[1]->setText(QString::number(totalCorrect));

        if (totalWords > 0)
            labels[2]->setText(QString("%1%").arg(avgAccuracy, 0, 'f', 1));
        else
            labels[2]->setText("--");
    }
}

void StatisticsPanel::onAccuracyDataReady(const QList<QPointF>& dataPoints)
{
    drawAccuracyChart(dataPoints);
}

void StatisticsPanel::drawAccuracyChart(const QList<QPointF>& dataPoints)
{
    // 清除旧图表
    if (m_chartView) {
        m_chartContainer->layout()->removeWidget(m_chartView);
        delete m_chartView;
        m_chartView = nullptr;
    }

    m_emptyHint->setVisible(dataPoints.isEmpty());

    if (dataPoints.isEmpty()) return;

    QLineSeries* series = new QLineSeries();
    series->setName("正确率 (%)");
    series->setColor(QColor("#38bdf8"));

    int maxX = 7;
    for (const QPointF& point : dataPoints) {
        series->append(point);
        if (point.x() > maxX) maxX = static_cast<int>(point.x());
    }

    QChart* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("");
    chart->setAnimationOptions(QChart::SeriesAnimations);
    chart->legend()->setVisible(false);
    chart->setBackgroundBrush(QBrush(QColor("#1e293b")));
    chart->setPlotAreaBackgroundBrush(QBrush(QColor("#1e293b")));
    chart->setPlotAreaBackgroundVisible(true);

    // X 轴
    QValueAxis* axisX = new QValueAxis();
    axisX->setTitleText("天数");
    axisX->setLabelFormat("%d");
    axisX->setTickCount(qMax(dataPoints.size() + 1, 2));
    axisX->setRange(0, maxX + 1);
    axisX->setLabelsColor(QColor("#94a3b8"));
    axisX->setTitleBrush(QBrush(QColor("#94a3b8")));
    axisX->setLinePenColor(QColor("#334155"));
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    // Y 轴
    QValueAxis* axisY = new QValueAxis();
    axisY->setTitleText("正确率 (%)");
    axisY->setLabelFormat("%.0f");
    axisY->setRange(0.0, 100.0);
    axisY->setTickCount(6);
    axisY->setLabelsColor(QColor("#94a3b8"));
    axisY->setTitleBrush(QBrush(QColor("#94a3b8")));
    axisY->setLinePenColor(QColor("#334155"));
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    m_chartView = new QChartView(chart, m_chartContainer);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setStyleSheet("background: transparent; border: none;");

    QVBoxLayout* chartLayout = qobject_cast<QVBoxLayout*>(m_chartContainer->layout());
    if (chartLayout) {
        // 在 emptyHint 后面插入
        int emptyIdx = chartLayout->indexOf(m_emptyHint);
        if (emptyIdx >= 0)
            chartLayout->insertWidget(emptyIdx + 1, m_chartView, 1);
        else
            chartLayout->addWidget(m_chartView, 1);
    }
}
