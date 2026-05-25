#include "FlashCard.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>

FlashCard::FlashCard(QWidget* parent) : QWidget(parent)
{
    setFixedSize(320, 280);
    setCursor(QCursor(Qt::PointingHandCursor));
}

void FlashCard::setWordEntry(const WordEntry& entry)
{
    m_entry = entry;
    m_isFavorite = entry.isFavorite;
    update();
}

void FlashCard::mousePressEvent(QMouseEvent* event)
{
    if (m_starRect.contains(event->pos())) {
        m_isFavorite = !m_isFavorite;
        emit favoriteClicked(m_isFavorite);
        update();
    }
}

void FlashCard::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 深色卡片背景
    QLinearGradient grad(0, 0, 0, height());
    grad.setColorAt(0, QColor("#1e293b"));
    grad.setColorAt(1, QColor("#0f172a"));

    painter.setBrush(grad);
    painter.setPen(QPen(QColor("#334155"), 1));
    painter.drawRoundedRect(0, 0, width(), height(), 16, 16);

    // 收藏五角星（右上角）
    m_starRect = QRect(width() - 44, 12, 32, 32);

    QPainterPath starPath;
    qreal cx = m_starRect.center().x();
    qreal cy = m_starRect.center().y();
    qreal r1 = 12;
    qreal r2 = 5;
    for (int i = 0; i < 10; ++i) {
        qreal r = (i % 2 == 0) ? r1 : r2;
        qreal angle = M_PI / 2 + i * M_PI / 5;
        qreal x = cx + r * cos(angle);
        qreal y = cy - r * sin(angle);
        if (i == 0) starPath.moveTo(x, y);
        else starPath.lineTo(x, y);
    }
    starPath.closeSubpath();

    painter.fillPath(starPath, m_isFavorite ? QColor("#fbbf24") : QColor("#475569"));
    painter.setPen(QPen(m_isFavorite ? QColor("#f59e0b") : QColor("#64748b"), 1));
    painter.drawPath(starPath);

    // 单词（大号红色）
    QFont font = painter.font();
    font.setPointSize(32);
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(QColor("#f87171"));
    painter.drawText(QRect(0, 35, width(), 50), Qt::AlignCenter, m_entry.word);

    // 音标
    font.setPointSize(14);
    font.setBold(false);
    font.setItalic(true);
    painter.setFont(font);
    if (m_entry.phonetic == "/" + m_entry.word + "/" || m_entry.phonetic.isEmpty()) {
        painter.setPen(QColor("#475569"));
        painter.drawText(QRect(0, 90, width(), 30), Qt::AlignCenter, "[音标待补充]");
    } else {
        painter.setPen(QColor("#94a3b8"));
        painter.drawText(QRect(0, 90, width(), 30), Qt::AlignCenter, m_entry.phonetic);
    }

    // 分隔线
    painter.setPen(QPen(QColor("#475569"), 1));
    painter.drawLine(40, 125, width() - 40, 125);

    // 释义
    font.setPointSize(13);
    font.setItalic(false);
    painter.setFont(font);
    painter.setPen(QColor("#e2e8f0"));
    painter.drawText(QRect(30, 135, width() - 60, 60), Qt::AlignCenter | Qt::TextWordWrap, m_entry.meaning);

    // 例句
    if (!m_entry.example.isEmpty() && m_entry.example != "[例句待补充]") {
        font.setPointSize(11);
        painter.setFont(font);
        painter.setPen(QColor("#64748b"));
        QString example = m_entry.example;
        if (example.length() > 50) example = example.left(47) + "...";
        painter.drawText(QRect(30, 205, width() - 60, 50), Qt::AlignCenter | Qt::TextWordWrap, 
                           "\"" + example + "\"");
    }
}
