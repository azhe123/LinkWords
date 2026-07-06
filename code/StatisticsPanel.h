#ifndef STATISTICSPANEL_H
#define STATISTICSPANEL_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QChartView>
#include <QChart>
#include <QLineSeries>
#include <QValueAxis>
#include "WordEntry.h"

class StatisticsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit StatisticsPanel(QWidget* parent = nullptr);
    void refresh();
    void refresh(const QStringList &filterWords);

public slots:
    void onAccuracyDataReady(const QList<QPointF>& dataPoints);

private:
    void drawAccuracyChart(const QList<QPointF>& dataPoints);
    void drawSummaryCards(int totalWords, int totalCorrect, double avgAccuracy);

    QWidget* m_chartContainer;
    QWidget* m_summaryContainer;
    QChartView* m_chartView;
    QLabel* m_emptyHint;

    int m_totalWords = 0;
    int m_totalCorrect = 0;
};

#endif
