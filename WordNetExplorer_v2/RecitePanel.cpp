#include "RecitePanel.h"
#include <QVBoxLayout>
#include <QLabel>

RecitePanel::RecitePanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f1535; border-radius: 16px; border: 1px solid #1a237e; margin: 20px;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* icon = new QLabel("📖", this);
    icon->setStyleSheet("font-size: 48px; background: transparent; border: none;");
    icon->setAlignment(Qt::AlignCenter);
    layout->addWidget(icon);

    QLabel* title = new QLabel("背诵模式", this);
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #00d4ff; background: transparent; border: none;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel* hint = new QLabel("选择卡组开始背诵\n预留接口: startRecite() / recordAnswer()", this);
    hint->setStyleSheet("font-size: 12px; color: #4a5568; background: transparent; border: none;");
    hint->setAlignment(Qt::AlignCenter);
    layout->addWidget(hint);
}

void RecitePanel::startRecite(const QVector<WordEntry>& deck)
{
    m_deck = deck;
    m_currentIndex = 0;
    // TODO: 实现背诵逻辑
}

void RecitePanel::showNextCard()
{
    if (m_currentIndex < m_deck.size() - 1) {
        m_currentIndex++;
    }
}

void RecitePanel::recordAnswer(bool correct, double timeSpent)
{
    Q_UNUSED(correct)
    Q_UNUSED(timeSpent)
    // TODO: 记录答题数据
}
