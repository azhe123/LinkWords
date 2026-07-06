#include "FlashCard.h"
#include "Theme.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QVariantAnimation>
#include <QTextDocument>
#include <QtMath>

FlashCard::FlashCard(QWidget* parent) : QWidget(parent)
{
    setMinimumSize(300, 350);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    setCursor(QCursor(Qt::PointingHandCursor));
}

void FlashCard::setWordEntry(const WordEntry& entry, bool animate)
{
    // 中止正在进行的动画
    if (m_convergeAnim) {
        m_convergeAnim->stop();
        m_convergeAnim->deleteLater();
        m_convergeAnim = nullptr;
    }
    if (m_flipAnim) {
        m_flipAnim->stop();
        m_flipAnim->deleteLater();
        m_flipAnim = nullptr;
    }

    m_entry = entry;
    m_isFavorite = entry.isFavorite;
    m_showBack = false;
    m_aiExample.clear();
    m_aiTranslation.clear();
    m_cacheValid = false;
    m_glossScrollOffset = 0;
    m_glossMaxScroll = 0;

    if (!animate) {
        // 非首页搜索跳过收敛动画，直接显示
        m_convergeProgress = 1.0;
        m_cacheValid = false;
        emit wordReady();
        update();
        return;
    }

    // 收敛动画：从四周平移到中间
    m_convergeProgress = 0.0;
    m_convergeAnim = new QPropertyAnimation(this, "convergeProgress", this);
    m_convergeAnim->setDuration(450);
    m_convergeAnim->setStartValue(0.0);
    m_convergeAnim->setEndValue(1.0);
    m_convergeAnim->setEasingCurve(QEasingCurve::OutCubic);
    connect(m_convergeAnim, &QPropertyAnimation::finished, this, [this]() {
        m_convergeProgress = 1.0;
        m_cacheValid = false;
        emit wordReady();
        update();
    });
    m_convergeAnim->start();
    update();
}

void FlashCard::setAiExample(const QString& example, const QString& translation)
{
    m_aiExample = example;
    m_aiTranslation = translation;
    m_cacheValid = false;
    update();
}

void FlashCard::setFlipProgress(qreal p)
{
    m_flipProgress = p;
    m_cacheValid = false;
    update();
}

void FlashCard::setConvergeProgress(qreal p)
{
    m_convergeProgress = p;
    update();
}

void FlashCard::resizeEvent(QResizeEvent* event)
{
    m_cacheValid = false;
    m_glossMaxScroll = 0;
    m_glossScrollOffset = 0;
    QWidget::resizeEvent(event);
}

void FlashCard::wheelEvent(QWheelEvent* event)
{
    if (m_glossMaxScroll > 0) {
        m_glossScrollOffset -= event->angleDelta().y() / 2;
        m_glossScrollOffset = qBound(0.0, m_glossScrollOffset, m_glossMaxScroll);
        update();
        event->accept();
    } else {
        QWidget::wheelEvent(event);
    }
}

// ============================================================
// 鼠标事件
// ============================================================
void FlashCard::mousePressEvent(QMouseEvent* event)
{
    QPoint pos = event->pos();

    if (m_starRect.contains(pos)) {
        m_isFavorite = !m_isFavorite;
        emit favoriteClicked(m_isFavorite);
        m_cacheValid = false;
        update();
        return;
    }

    if (m_flipRect.contains(pos)) {
        if (m_flipAnim && m_flipAnim->state() == QAbstractAnimation::Running)
            return;

        m_flipAnim = new QPropertyAnimation(this, "flipProgress", this);
        m_flipAnim->setDuration(500);
        m_flipAnim->setStartValue(0.0);
        m_flipAnim->setEndValue(1.0);
        m_flipAnim->setEasingCurve(QEasingCurve::InOutCubic);

        // 在中间点 (50%) 切换正面/背面
        connect(m_flipAnim, &QPropertyAnimation::valueChanged, this, [this](const QVariant& val) {
            qreal p = val.toReal();
            if (p >= 0.5 && p - 0.1 < 0.5) {
                // 刚过 50% 时切换内容
            }
        });

        connect(m_flipAnim, &QPropertyAnimation::finished, this, [this]() {
            m_showBack = !m_showBack;
            m_flipProgress = 0.0;
            m_flipAnim->deleteLater();
            m_flipAnim = nullptr;
            m_cacheValid = false;
            update();
        });

        // 动画开始时立即开始翻转
        m_flipAnim->start();
        m_cacheValid = false;
        update();
        return;
    }

    if (m_aiBtnRect.contains(pos) && m_showBack) {
        emit generateAiExample(m_entry.word);
        return;
    }
}

// ============================================================
// 绘制事件
// ============================================================
void FlashCard::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    auto c = Theme::colors();

    // ========== 收敛动画阶段：四个方向文字平移到中间 ==========
    if (m_convergeProgress < 1.0 && !m_entry.word.isEmpty()) {
        // 卡片背景
        QLinearGradient grad(0, 0, 0, height());
        grad.setColorAt(0, QColor(c.cardBg));
        grad.setColorAt(1, QColor(c.cardAltBg));
        painter.setBrush(grad);
        painter.setPen(QPen(QColor(c.border), 1));
        painter.drawRoundedRect(0, 0, width(), height(), 16, 16);

        // 收藏星标（初始不显示）
        painter.setPen(QPen(QColor("#64748b"), 2));
        painter.setBrush(Qt::NoBrush);
        QPainterPath starPath;
        qreal cx = width() - 28, cy = 28, r1 = 12, r2 = 5;
        for (int i = 0; i < 10; ++i) {
            qreal r = (i % 2 == 0) ? r1 : r2;
            qreal angle = M_PI / 2 + i * M_PI / 5;
            qreal x = cx + r * cos(angle);
            qreal y = cy - r * sin(angle);
            if (i == 0) starPath.moveTo(x, y);
            else starPath.lineTo(x, y);
        }
        starPath.closeSubpath();
        painter.drawPath(starPath);

        // 从四个方向汇聚到中间
        qreal progress = m_convergeProgress;
        QFont font = painter.font();
        font.setPointSize(32);
        font.setBold(true);
        painter.setFont(font);

        // 四个副本的起始偏移量（相对于中心）
        struct Ghost { qreal offsetX; qreal offsetY; };
        Ghost ghosts[] = {
            { -width() * 0.4, 0 },          // 左
            { width() * 0.4, 0 },           // 右
            { 0, -height() * 0.35 },         // 上
            { 0, height() * 0.35 }           // 下
        };

        int alpha = static_cast<int>(120 * (1.0 - progress * progress));
        painter.setPen(QColor(248, 113, 113, alpha));

        for (const auto& g : ghosts) {
            qreal offsetX = g.offsetX * (1.0 - progress);
            qreal offsetY = g.offsetY * (1.0 - progress);
            qreal drawX = width() / 2.0 + offsetX;
            qreal drawY = height() / 2.0 + offsetY;
            painter.drawText(QRectF(drawX - 100, drawY - 30, 200, 60), Qt::AlignCenter, m_entry.word);
        }

        // 中心的主文字（渐显 + 放大）
        qreal centerScale = 0.5 + 0.5 * progress;
        qreal centerAlpha = 255 * progress;

        painter.save();
        painter.translate(width() / 2.0, height() / 2.0);
        painter.scale(centerScale, centerScale);
        painter.translate(-width() / 2.0, -height() / 2.0);
        painter.setPen(QColor(248, 113, 113, static_cast<int>(centerAlpha)));
        painter.drawText(QRect(0, 0, width(), height()), Qt::AlignCenter, m_entry.word);
        painter.restore();

        return; // 收敛动画期间不绘制其他内容
    }

    // ========== 翻转动画阶段 ==========
    if (m_flipProgress > 0.0 && m_flipProgress < 1.0) {
        qreal p = m_flipProgress;

        // 水平缩放：前段 1→0，后段 0→1
        qreal scaleX;
        if (p < 0.5) {
            scaleX = 1.0 - p * 2.0; // 1.0 → 0.0
        } else {
            scaleX = (p - 0.5) * 2.0; // 0.0 → 1.0
        }

        // 根据当前显示面决定前半段画哪一面
        bool showingFront;
        if (m_showBack) {
            // 背面→正面：前半段(0-0.5)显示背面，后半段(0.5-1.0)显示正面
            showingFront = (p >= 0.5);
        } else {
            // 正面→背面：前半段(0-0.5)显示正面，后半段(0.5-1.0)显示背面
            showingFront = (p < 0.5);
        }

        // 绘制翻转效果
        painter.save();
        painter.translate(width() / 2.0, 0);
        painter.scale(scaleX, 1.0);
        painter.translate(-width() / 2.0, 0);

        if (showingFront)
            paintFront(painter);
        else
            paintBack(painter);

        painter.restore();
        return;
    }

    // ========== 正常显示 ==========
    if (m_showBack)
        paintBack(painter);
    else
        paintFront(painter);
}

// ============================================================
// 正面绘制
// ============================================================
void FlashCard::paintFront(QPainter& painter)
{
    auto c = Theme::colors();
    QLinearGradient grad(0, 0, 0, height());
    grad.setColorAt(0, QColor(c.cardBg));
    grad.setColorAt(1, QColor(c.cardAltBg));

    painter.setBrush(grad);
    painter.setPen(QPen(QColor(c.border), 1));
    painter.drawRoundedRect(0, 0, width(), height(), 16, 16);

    // 收藏星标
    m_starRect = QRect(width() - 44, 12, 32, 32);
    QPainterPath starPath;
    qreal cx = m_starRect.center().x();
    qreal cy = m_starRect.center().y();
    qreal r1 = 12, r2 = 5;
    for (int i = 0; i < 10; ++i) {
        qreal r = (i % 2 == 0) ? r1 : r2;
        qreal angle = M_PI / 2 + i * M_PI / 5;
        qreal x = cx + r * cos(angle);
        qreal y = cy - r * sin(angle);
        if (i == 0) starPath.moveTo(x, y);
        else starPath.lineTo(x, y);
    }
    starPath.closeSubpath();
    if (m_isFavorite) {
        painter.setBrush(QColor("#fbbf24"));
        painter.setPen(QPen(QColor("#f59e0b"), 1));
    } else {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor("#64748b"), 2));
    }
    painter.drawPath(starPath);

    // 单词
    QFont font = painter.font();
    font.setBold(true);
    // 根据单词长度自动缩小字号
    int wordLen = m_entry.word.length();
    int fontSize = 32;
    if (wordLen > 12) fontSize = 22;
    else if (wordLen > 9) fontSize = 26;
    else if (wordLen > 7) fontSize = 28;
    font.setPointSize(fontSize);
    painter.setFont(font);
    painter.setPen(QColor("#f87171"));
    painter.drawText(QRect(0, 35, width(), 50), Qt::AlignCenter, m_entry.word);

    // 翻转提示
    m_flipRect = QRect(width() / 2 - 40, height() - 40, 80, 24);
    painter.setPen(QPen(QColor(c.borderSubtle), 1, Qt::DashLine));
    painter.drawRoundedRect(m_flipRect, 8, 8);
    font.setPointSize(9);
    font.setBold(false);
    font.setItalic(false);
    painter.setFont(font);
    painter.setPen(QColor(c.textMuted));
    painter.drawText(m_flipRect, Qt::AlignCenter, "点击翻转");
}

// ============================================================
// 背面绘制（上下布局，保留可滚动释义/蓝色高亮/无引号）
// ============================================================
void FlashCard::paintBack(QPainter& painter)
{
    auto c = Theme::colors();
    QLinearGradient grad(0, 0, 0, height());
    grad.setColorAt(0, QColor(c.cardBg));
    grad.setColorAt(1, QColor(c.cardAltBg));

    painter.setBrush(grad);
    painter.setPen(QPen(QColor(c.border), 1));
    painter.drawRoundedRect(0, 0, width(), height(), 16, 16);

    // 收藏星标
    m_starRect = QRect(width() - 44, 12, 32, 32);
    QPainterPath starPath;
    qreal cx = m_starRect.center().x();
    qreal cy = m_starRect.center().y();
    qreal r1 = 12, r2 = 5;
    for (int i = 0; i < 10; ++i) {
        qreal r = (i % 2 == 0) ? r1 : r2;
        qreal angle = M_PI / 2 + i * M_PI / 5;
        qreal x = cx + r * cos(angle);
        qreal y = cy - r * sin(angle);
        if (i == 0) starPath.moveTo(x, y);
        else starPath.lineTo(x, y);
    }
    starPath.closeSubpath();
    if (m_isFavorite) {
        painter.setBrush(QColor("#fbbf24"));
        painter.setPen(QPen(QColor("#f59e0b"), 1));
    } else {
        painter.setBrush(Qt::NoBrush);
        painter.setPen(QPen(QColor("#64748b"), 2));
    }
    painter.drawPath(starPath);

    // 分隔线
    QFont font = painter.font();
    painter.setPen(QPen(QColor(c.borderSubtle), 1));
    painter.drawLine(20, 50, width() - 20, 50);

    int currentY = 60;
    int contentBot = height() - 55;

    // ========== 上方：中文释义 + 可滚动英文释义 ==========
    // 中文释义
    font.setPointSize(14);
    font.setBold(true);
    painter.setFont(font);
    painter.setPen(QColor("#fbbf24"));
    QRect meaningRect(20, currentY, width() - 40, contentBot - currentY);
    meaningRect = painter.boundingRect(meaningRect, Qt::AlignHCenter | Qt::TextWordWrap, m_entry.meaning);
    painter.drawText(meaningRect, Qt::AlignHCenter | Qt::TextWordWrap, m_entry.meaning);
    currentY = meaningRect.bottom() + 6;

    // 英文释义（可滚动）
    if (!m_entry.gloss.isEmpty()) {
        font.setPointSize(11);
        font.setBold(false);
        font.setItalic(true);
        painter.setFont(font);

        int glossAvailH = contentBot - currentY;
        QRect totalGloss = painter.boundingRect(QRect(0, 0, width() - 40, 5000),
            Qt::AlignHCenter | Qt::TextWordWrap, m_entry.gloss);
        int glossTotalH = totalGloss.height() + 8;

        m_glossMaxScroll = qMax(0, glossTotalH - glossAvailH);
        m_glossScrollOffset = qBound(0.0, m_glossScrollOffset, m_glossMaxScroll);

        painter.setPen(QColor(c.textSecondary));
        if (m_glossMaxScroll > 0) {
            painter.save();
            painter.setClipRect(20, currentY, width() - 40, glossAvailH);
        }
        QRect drawRect(20, currentY - m_glossScrollOffset, width() - 40,
                       glossTotalH + m_glossMaxScroll);
        painter.drawText(drawRect, Qt::AlignHCenter | Qt::TextWordWrap, m_entry.gloss);
        if (m_glossMaxScroll > 0)
            painter.restore();

        // 当前 Y 推进到英文释义可视区域的底部
        currentY += qMin(glossTotalH, glossAvailH) + 6;
    }

    // ========== 下方：AI 例句（查询单词蓝色高亮） ==========
    QString exampleText;
    if (!m_aiExample.isEmpty())
        exampleText = m_aiExample;
    else if (!m_entry.example.isEmpty())
        exampleText = m_entry.example;

    if (!exampleText.isEmpty()) {
        font.setPointSize(11);
        font.setBold(false);
        font.setItalic(false);
        painter.setFont(font);

        // 用 QTextDocument 渲染混色文本
        QString escapedText = exampleText.toHtmlEscaped();
        QString escapedWord = m_entry.word.toHtmlEscaped();
        int idx = escapedText.toLower().indexOf(escapedWord.toLower());

        QString html;
        if (idx >= 0) {
            html = "<div style='color:" + c.textPrimary + "; font-size:11pt;'>"
                   + escapedText.left(idx)
                   + "<span style='color:#38bdf8; font-weight:bold;'>"
                   + escapedText.mid(idx, escapedWord.length())
                   + "</span>"
                   + escapedText.mid(idx + escapedWord.length())
                   + "</div>";
        } else {
            html = "<div style='color:" + c.textPrimary + "; font-size:11pt;'>"
                   + escapedText + "</div>";
        }

        if (!m_aiTranslation.isEmpty()) {
            html += "<div style='color:" + c.textMuted
                    + "; font-size:10pt; font-style:italic; margin-top:4px;'>"
                    + m_aiTranslation.toHtmlEscaped() + "</div>";
        }

        QTextDocument doc;
        doc.setDefaultFont(font);
        doc.setHtml(html);
        doc.setTextWidth(width() - 40);

        painter.save();
        painter.translate(20, currentY);
        doc.drawContents(&painter);
        painter.restore();
    }

    // ========== 底部按钮 ==========
    m_aiBtnRect = QRect(width() / 2 - 60, height() - 45, 120, 28);
    painter.setBrush(QColor(c.cardAltBg));
    painter.setPen(QPen(QColor("#38bdf8"), 1));
    painter.drawRoundedRect(m_aiBtnRect, 10, 10);
    font.setPointSize(10);
    font.setBold(false);
    painter.setFont(font);
    painter.setPen(QColor("#38bdf8"));
    painter.drawText(m_aiBtnRect, Qt::AlignCenter, "AI 生成例句");

    m_flipRect = QRect(10, height() - 45, 80, 24);
    painter.setPen(QPen(QColor(c.borderSubtle), 1, Qt::DashLine));
    painter.drawRoundedRect(m_flipRect, 8, 8);
    font.setPointSize(9);
    painter.setFont(font);
    painter.setPen(QColor(c.textMuted));
    painter.drawText(m_flipRect, Qt::AlignCenter, "翻转");
}
