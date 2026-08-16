#include "PracticePanel.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>

PracticePanel::PracticePanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f1535; border-radius: 16px; border: 1px solid #1a237e; margin: 20px;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(20);

    QLabel* icon = new QLabel("✏️", this);
    icon->setStyleSheet("font-size: 48px; background: transparent; border: none;");
    icon->setAlignment(Qt::AlignCenter);
    layout->addWidget(icon);

    QLabel* title = new QLabel("填空练习", this);
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #00d4ff; background: transparent; border: none;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel* hint = new QLabel("选择卡组开始填空练习\n\n预留接口:\nstartPractice(deck)\ncheckAnswer(answer)\nnextQuestion()", this);
    hint->setStyleSheet("font-size: 13px; color: #4a5568; background: transparent; border: none; line-height: 1.6;");
    hint->setAlignment(Qt::AlignCenter);
    layout->addWidget(hint);

    // 示例输入框（占位）
    QLineEdit* exampleInput = new QLineEdit(this);
    exampleInput->setPlaceholderText("在此输入答案...");
    exampleInput->setStyleSheet(R"(
        QLineEdit {
            background: #0a0e27;
            color: white;
            border: 2px solid #1a237e;
            border-radius: 8px;
            padding: 10px;
            font-size: 14px;
            max-width: 300px;
        }
    )");
    exampleInput->setEnabled(false);
    layout->addWidget(exampleInput, 0, Qt::AlignHCenter);

    QPushButton* btn = new QPushButton("开始练习（预留）", this);
    btn->setStyleSheet(R"(
        QPushButton {
            background: #1a237e;
            color: #00d4ff;
            border: 2px solid #00d4ff;
            border-radius: 8px;
            padding: 10px 30px;
            font-size: 14px;
        }
    )");
    btn->setEnabled(false);
    layout->addWidget(btn, 0, Qt::AlignHCenter);

    layout->addStretch();
}

void PracticePanel::startPractice(const QVector<WordEntry>& deck)
{
    m_deck = deck;
    m_currentIndex = 0;
    // TODO: 实现练习逻辑
}

void PracticePanel::checkAnswer(const QString& userAnswer)
{
    Q_UNUSED(userAnswer)
    // TODO: 检查答案
}

void PracticePanel::nextQuestion()
{
    if (m_currentIndex < m_deck.size() - 1) {
        m_currentIndex++;
    } else {
        emit practiceFinished();
    }
}
