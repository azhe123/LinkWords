#include "SearchBar.h"
#include <QHBoxLayout>

SearchBar::SearchBar(QWidget* parent) : QWidget(parent)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(12);
    layout->setContentsMargins(0, 0, 0, 0);

    m_input = new QLineEdit(this);
    m_input->setPlaceholderText("输入单词查询...");
    m_input->setStyleSheet(R"(
        QLineEdit {
            padding: 12px 16px;
            border: 2px solid #e2e8f0;
            border-radius: 12px;
            font-size: 14px;
            background: white;
            color: #1e293b;
        }
        QLineEdit:focus {
            border-color: #4f46e5;
        }
    )");

    m_searchBtn = new QPushButton("查询", this);
    m_searchBtn->setStyleSheet(R"(
        QPushButton {
            padding: 12px 28px;
            background: #4f46e5;
            color: white;
            border: none;
            border-radius: 12px;
            font-size: 14px;
            font-weight: bold;
        }
        QPushButton:hover {
            background: #4338ca;
        }
    )");
    m_searchBtn->setCursor(Qt::PointingHandCursor);

    layout->addWidget(m_input);
    layout->addWidget(m_searchBtn);

    connect(m_searchBtn, &QPushButton::clicked, this, &SearchBar::onSearchClicked);
    connect(m_input, &QLineEdit::returnPressed, this, &SearchBar::onSearchClicked);
}

void SearchBar::setText(const QString& text)
{
    m_input->setText(text);
}

void SearchBar::onSearchClicked()
{
    QString word = m_input->text().trimmed();
    if (!word.isEmpty()) {
        emit searchRequested(word);
    }
}
