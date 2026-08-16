#ifndef RECITEPANEL_H
#define RECITEPANEL_H

#include <QWidget>
#include "WordEntry.h"

// ============================================
// 背诵面板 - 预留接口
// ============================================

class RecitePanel : public QWidget
{
    Q_OBJECT

public:
    explicit RecitePanel(QWidget* parent = nullptr);

    void startRecite(const QVector<WordEntry>& deck);  // 开始背诵
    void showNextCard();                                 // 显示下一张
    void recordAnswer(bool correct, double timeSpent);   // 记录答题

signals:
    void reciteFinished();  // 背诵完成

private:
    QVector<WordEntry> m_deck;
    int m_currentIndex = 0;
    // TODO: 实现卡片翻转、计时、记录逻辑
};

#endif // RECITEPANEL_H
