#include "LoadingWidget.h"
#include <QGraphicsOpacityEffect>

LoadingWidget::LoadingWidget(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(16);

    m_titleLabel = new QLabel("LinkWords", this);
    m_titleLabel->setStyleSheet("font-size: 42px; font-weight: bold; color: #f87171; background: transparent;");
    m_titleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_titleLabel);

    m_subtitleLabel = new QLabel("单词关联学习系统", this);
    m_subtitleLabel->setStyleSheet("font-size: 16px; color: #94a3b8; background: transparent;");
    m_subtitleLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_subtitleLabel);

    layout->addSpacing(20);

    m_statusLabel = new QLabel("正在启动中...", this);
    m_statusLabel->setStyleSheet("font-size: 13px; color: #64748b; background: transparent;");
    m_statusLabel->setAlignment(Qt::AlignCenter);
    layout->addWidget(m_statusLabel);

    m_progressBar = new QProgressBar(this);
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);
    m_progressBar->setFixedWidth(360);
    m_progressBar->setFixedHeight(6);
    m_progressBar->setTextVisible(false);
    m_progressBar->setStyleSheet(R"(
        QProgressBar {
            background: #1e293b;
            border: none;
            border-radius: 3px;
        }
        QProgressBar::chunk {
            background: qlineargradient(x1:0, y1:0, x2:1, y2:0,
                stop:0 #f87171, stop:1 #38bdf8);
            border-radius: 3px;
        }
    )");
    m_progressBar->setVisible(false);  // 初始隐藏，setProgress 时再显示
    layout->addWidget(m_progressBar, 0, Qt::AlignCenter);

    // 初始淡入动画
    QGraphicsOpacityEffect* opacityEffect = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(opacityEffect);
    opacityEffect->setOpacity(0.0);

    QPropertyAnimation* fadeIn = new QPropertyAnimation(opacityEffect, "opacity", this);
    fadeIn->setDuration(500);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);
    fadeIn->start();
}

void LoadingWidget::setProgress(int current, int total)
{
    if (!m_progressBar->isVisible())
        m_progressBar->setVisible(true);
    int pct = total > 0 ? qBound(0, static_cast<int>(100.0 * current / total), 100) : 0;
    m_progressBar->setValue(pct);
    m_statusLabel->setText(QString("正在加载词库... %1 / %2").arg(current).arg(total));
}

void LoadingWidget::setStatusText(const QString& text)
{
    m_statusLabel->setText(text);
}

void LoadingWidget::setFinished()
{
    m_progressBar->setValue(100);
    m_statusLabel->setText("词库加载完成");
}
