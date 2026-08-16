#ifndef PRACTICEPANEL_H
#define PRACTICEPANEL_H

#include <QWidget>
#include "WordEntry.h"

// ============================================
// 填空练习面板 - 预留接口
// ============================================

class PracticePanel : public QWidget
{
    Q_OBJECT

public:
    explicit PracticePanel(QWidget* parent = nullptr);

    void startPractice(const QVector<WordEntry>& deck);  // 开始填空练习
    void checkAnswer(const QString& userAnswer);         // 检查答案
    void nextQuestion();                                   // 下一题

signals:
    void practiceFinished();  // 练习完成

private:
    QVector<WordEntry> m_deck;
    int m_currentIndex = 0;
    // TODO: 实现填空练习逻辑
};

#endif // PRACTICEPANEL_H
