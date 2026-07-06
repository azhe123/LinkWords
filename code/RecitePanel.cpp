#include "RecitePanel.h"
#include "StudyRecorder.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QPainter>
#include <QDateTime>
#include <QGraphicsDropShadowEffect>

RecitePanel::RecitePanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setSpacing(20);

    // 进度
    m_progressLabel = new QLabel("准备开始", this);
    m_progressLabel->setStyleSheet("font-size: 14px; color: #64748b; border: none;");
    m_progressLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_progressLabel);

    // 单词卡片
    m_cardFrame = new QFrame(this);
    m_cardFrame->setStyleSheet(R"(
        QFrame {
            background: #1e293b;
            border-radius: 20px;
            border: 1px solid #334155;
        }
    )");
    m_cardFrame->setFixedSize(400, 300);

    QGraphicsDropShadowEffect* shadow = new QGraphicsDropShadowEffect(m_cardFrame);
    shadow->setBlurRadius(30);
    shadow->setColor(QColor(0, 0, 0, 100));
    shadow->setOffset(0, 6);
    m_cardFrame->setGraphicsEffect(shadow);

    QVBoxLayout* cardLayout = new QVBoxLayout(m_cardFrame);
    cardLayout->setSpacing(12);
    cardLayout->setContentsMargins(30, 20, 30, 20);

    m_wordLabel = new QLabel("", m_cardFrame);
    m_wordLabel->setStyleSheet("font-size: 36px; font-weight: bold; color: #f87171; border: none;");
    m_wordLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(m_wordLabel);

    m_phoneticLabel = new QLabel("", m_cardFrame);
    m_phoneticLabel->setStyleSheet("font-size: 14px; color: #94a3b8; font-style: italic; border: none;");
    m_phoneticLabel->setAlignment(Qt::AlignCenter);
    cardLayout->addWidget(m_phoneticLabel);

    m_meaningEdit = new QTextEdit(m_cardFrame);
    m_meaningEdit->setReadOnly(true);
    m_meaningEdit->setStyleSheet(R"(
        QTextEdit { background: transparent; border: none; color: #e2e8f0; font-size: 16px; }
        QScrollBar:vertical { width: 4px; background: #1e293b; }
        QScrollBar::handle:vertical { background: #475569; border-radius: 2px; min-height: 20px; }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0px; }
    )");
    m_meaningEdit->setAlignment(Qt::AlignCenter);
    m_meaningEdit->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_meaningEdit->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_meaningEdit->setVisible(false);
    cardLayout->addWidget(m_meaningEdit, 1);

    m_exampleLabel = new QLabel("", m_cardFrame);
    m_exampleLabel->setStyleSheet("font-size: 12px; color: #64748b; border: none; font-style: italic;");
    m_exampleLabel->setAlignment(Qt::AlignCenter);
    m_exampleLabel->setWordWrap(true);
    cardLayout->addWidget(m_exampleLabel);

    mainLayout->addWidget(m_cardFrame, 0, Qt::AlignCenter);

    // 操作按钮
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(20);
    btnLayout->setAlignment(Qt::AlignCenter);

    m_flipBtn = new QPushButton("显示答案", this);
    m_flipBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #38bdf8;
            border: 2px solid #38bdf8; border-radius: 12px;
            padding: 12px 32px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #38bdf8; color: #0f172a; }
    )");
    connect(m_flipBtn, &QPushButton::clicked, this, &RecitePanel::onFlipClicked);
    btnLayout->addWidget(m_flipBtn);

    m_knowBtn = new QPushButton("认识 ✓", this);
    m_knowBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a; color: #34d399;
            border: 2px solid #34d399; border-radius: 12px;
            padding: 12px 32px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #34d399; color: #0f172a; }
    )");
    m_knowBtn->setVisible(false);
    connect(m_knowBtn, &QPushButton::clicked, this, &RecitePanel::onKnow);
    btnLayout->addWidget(m_knowBtn);

    m_notKnowBtn = new QPushButton("不认识 ✗", this);
    m_notKnowBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a; color: #f87171;
            border: 2px solid #f87171; border-radius: 12px;
            padding: 12px 32px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #f87171; color: #0f172a; }
    )");
    m_notKnowBtn->setVisible(false);
    connect(m_notKnowBtn, &QPushButton::clicked, this, &RecitePanel::onNotKnow);
    btnLayout->addWidget(m_notKnowBtn);

    mainLayout->addLayout(btnLayout);

    // 返回收藏页面按钮（背诵完成后显示）
    m_returnBtn = new QPushButton("← 返回收藏页面", this);
    m_returnBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a; color: #fbbf24;
            border: 2px solid #fbbf24; border-radius: 12px;
            padding: 12px 32px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #fbbf24; color: #0f172a; }
    )");
    m_returnBtn->setVisible(false);
    connect(m_returnBtn, &QPushButton::clicked, this, &RecitePanel::returnToFavorites);
    mainLayout->addWidget(m_returnBtn, 0, Qt::AlignCenter);
}

void RecitePanel::startRecite(const QVector<WordEntry>& deck)
{
    m_deck = deck;
    m_currentIndex = 0;
    m_correctCount = 0;
    m_firstCorrectCount = 0;
    m_firstAttemptRecorded.clear();
    m_initialTotal = deck.size();
    m_showingAnswer = false;
    showCard();
}

void RecitePanel::showCard()
{
    // 已认识的单词从列表中移除，列表为空时完成
    if (m_deck.isEmpty()) {
        int pct = m_initialTotal > 0 ? m_firstCorrectCount * 100 / m_initialTotal : 0;
        m_wordLabel->setText("背诵完成！");
        m_phoneticLabel->setText(QString("正确率: %1%").arg(pct));
        m_meaningEdit->clear();
        m_meaningEdit->setVisible(false);
        m_exampleLabel->setText("");
        m_flipBtn->setVisible(false);
        m_knowBtn->setVisible(false);
        m_notKnowBtn->setVisible(false);
        m_returnBtn->setVisible(true);
        m_progressLabel->setText("全部完成");
        emit reciteFinished();
        return;
    }

    // 循环到末尾时回到开头
    if (m_currentIndex >= m_deck.size())
        m_currentIndex = 0;

    const WordEntry& entry = m_deck[m_currentIndex];
    m_progressLabel->setText(QString("已认识: %1/%2").arg(m_correctCount).arg(m_initialTotal));

    m_wordLabel->setText(entry.word);
    m_phoneticLabel->setText(entry.phonetic.isEmpty() ? "" : entry.phonetic);
    m_meaningEdit->clear();
    m_meaningEdit->setVisible(false);
    m_exampleLabel->setText("");
    m_flipBtn->setVisible(true);
    m_knowBtn->setVisible(false);
    m_notKnowBtn->setVisible(false);
    m_showingAnswer = false;
}

void RecitePanel::onFlipClicked()
{
    const WordEntry& entry = m_deck[m_currentIndex];
    QString meaning = entry.meaning;
    if (!entry.gloss.isEmpty())
        meaning += "\n" + entry.gloss;

    // 1. 抓取正面快照
    m_frontPixmap = m_cardFrame->grab(QRect(0, 0, m_cardFrame->width(), m_cardFrame->height()));

    // 2. 设置背面内容
    m_wordLabel->setText(""); // 离屏渲染时清空，确保背面快照只有释义
    m_meaningEdit->setHtml("<div style='color:#e2e8f0; font-size:16px; text-align:center;'>"
                           + meaning.toHtmlEscaped().replace("\n", "<br>")
                           + "</div>");
    m_meaningEdit->setVisible(true);
    m_phoneticLabel->setText(entry.word + "  " + (entry.phonetic.isEmpty() ? "" : entry.phonetic));
    m_exampleLabel->setText(entry.example.isEmpty() ? "" : "\"" + entry.example + "\"");

    // 3. 离屏渲染获取背面快照（不触发屏幕刷新）
    QPixmap offscreen(m_cardFrame->size());
    offscreen.fill(Qt::transparent);
    m_cardFrame->render(&offscreen);
    m_backPixmap = offscreen;

    // 4. 用正面快照覆盖卡片，再重置正面，全程无闪烁
    QLabel* flipOverlay = new QLabel(m_cardFrame->parentWidget());
    flipOverlay->setFixedSize(m_cardFrame->size());
    flipOverlay->move(m_cardFrame->pos());
    flipOverlay->setPixmap(m_frontPixmap);  // 立即显示正面
    flipOverlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    flipOverlay->show();
    flipOverlay->raise();

    // 5. 重置卡片为正面（被覆盖层遮住，用户看不到）
    showCard();

    // 6. 启动翻转动画
    flipCard(flipOverlay);
}

void RecitePanel::flipCard(QLabel* flipOverlay)
{
    if (m_flipAnim) {
        m_flipAnim->stop();
        m_flipAnim->deleteLater();
        m_flipAnim = nullptr;
    }

    m_flipAnim = new QVariantAnimation(this);
    m_flipAnim->setDuration(500);
    m_flipAnim->setStartValue(0.0);
    m_flipAnim->setEndValue(1.0);
    m_flipAnim->setEasingCurve(QEasingCurve::InOutCubic);

    connect(m_flipAnim, &QVariantAnimation::valueChanged, this, [this, flipOverlay](const QVariant& val) {
        qreal p = val.toReal();

        QPixmap render(m_cardFrame->width(), m_cardFrame->height());
        render.fill(Qt::transparent);
        QPainter painter(&render);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setRenderHint(QPainter::SmoothPixmapTransform);

        if (p < 0.5) {
            // 前半段：正面从 1→0 缩放
            qreal scaleX = 1.0 - p * 2.0;
            if (scaleX > 0.01) {
                painter.save();
                painter.translate(m_cardFrame->width() / 2.0, 0);
                painter.scale(scaleX, 1.0);
                painter.translate(-m_cardFrame->width() / 2.0, 0);
                painter.drawPixmap(0, 0, m_frontPixmap);
                painter.restore();
            }
        } else {
            // 后半段：背面从 0→1 缩放
            qreal scaleX = (p - 0.5) * 2.0;
            if (scaleX > 0.01) {
                painter.save();
                painter.translate(m_cardFrame->width() / 2.0, 0);
                painter.scale(scaleX, 1.0);
                painter.translate(-m_cardFrame->width() / 2.0, 0);
                painter.drawPixmap(0, 0, m_backPixmap);
                painter.restore();
            }
        }

        painter.end();
        flipOverlay->setPixmap(render);
    });

    connect(m_flipAnim, &QVariantAnimation::finished, this, [this, flipOverlay]() {
        flipOverlay->deleteLater();
        m_flipAnim->deleteLater();
        m_flipAnim = nullptr;

        // 显示背面内容（单词保持正面的字体样式）
        const WordEntry& entry = m_deck[m_currentIndex];
        m_wordLabel->setText(entry.word);  // 保持正面相同的 36px 粗体红色
        m_phoneticLabel->setText(entry.phonetic.isEmpty() ? "" : entry.phonetic);
        QString meaning = entry.meaning;
        if (!entry.gloss.isEmpty())
            meaning += "\n" + entry.gloss;
        m_meaningEdit->setHtml("<div style='color:#e2e8f0; font-size:16px; text-align:center;'>"
                               + meaning.toHtmlEscaped().replace("\n", "<br>")
                               + "</div>");
        m_meaningEdit->setVisible(true);
        m_exampleLabel->setText(entry.example.isEmpty() ? "" : "\"" + entry.example + "\"");

        m_flipBtn->setVisible(false);
        m_knowBtn->setVisible(true);
        m_notKnowBtn->setVisible(true);
        m_showingAnswer = true;
    });

    m_flipAnim->start();
}

void RecitePanel::onKnow()
{
    StudyRecorder::instance().recordAnswer(m_deck[m_currentIndex].word, true, 0);
    // 首次背诵正确计入正确率
    if (!m_firstAttemptRecorded.contains(m_deck[m_currentIndex].word)) {
        m_firstAttemptRecorded.insert(m_deck[m_currentIndex].word);
        m_firstCorrectCount++;
    }
    m_correctCount++;
    m_deck.removeAt(m_currentIndex);  // 认识的单词移出背诵列表
    // m_currentIndex 不变，后面的单词自动补位
    m_showingAnswer = false;
    showCard();
}

void RecitePanel::onNotKnow()
{
    StudyRecorder::instance().recordAnswer(m_deck[m_currentIndex].word, false, 0);
    // 标记为已作答（不计入首次正确）
    m_firstAttemptRecorded.insert(m_deck[m_currentIndex].word);
    m_currentIndex++;  // 跳到下一个单词，不认识的单词留在列表中稍后重现
    m_showingAnswer = false;
    showCard();
}
