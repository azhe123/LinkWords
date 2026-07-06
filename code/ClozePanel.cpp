#include "ClozePanel.h"
#include "BackendManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QFrame>
#include <QMessageBox>
#include <QDialog>
#include <QScrollArea>
#include <QRegularExpression>
#include <random>
#include <algorithm>

ClozePanel::ClozePanel(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void ClozePanel::setupUI()
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(40, 30, 40, 30);

    // 标题
    m_titleLabel = new QLabel("完型检测", this);
    m_titleLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #fbbf24; border: none;");
    mainLayout->addWidget(m_titleLabel);

    // 进度和得分
    QHBoxLayout* infoLayout = new QHBoxLayout();
    m_progressLabel = new QLabel("第 0/0 页", this);
    m_progressLabel->setStyleSheet("font-size: 14px; color: #94a3b8; border: none;");
    infoLayout->addWidget(m_progressLabel);
    infoLayout->addStretch();

    m_viewWordsBtn = new QPushButton("查看卡组单词", this);
    m_viewWordsBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent; color: #38bdf8; border: 1px solid #38bdf8;
            border-radius: 6px; padding: 4px 14px; font-size: 12px;
        }
        QPushButton:hover { background: #38bdf8; color: #0f172a; }
    )");
    m_viewWordsBtn->setVisible(false);
    connect(m_viewWordsBtn, &QPushButton::clicked, this, &ClozePanel::onViewWords);
    infoLayout->addWidget(m_viewWordsBtn);

    m_scoreLabel = new QLabel("正确: 0/0", this);
    m_scoreLabel->setStyleSheet("font-size: 14px; color: #34d399; border: none;");
    infoLayout->addWidget(m_scoreLabel);
    mainLayout->addLayout(infoLayout);

    // 题目容器（滚动）
    QScrollArea* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("background: transparent; border: none;");
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_pageContainer = new QWidget();
    m_pageContainer->setStyleSheet("background: transparent;");
    m_pageLayout = new QVBoxLayout(m_pageContainer);
    m_pageLayout->setSpacing(16);
    m_pageLayout->setContentsMargins(0, 0, 0, 0);
    scroll->setWidget(m_pageContainer);
    mainLayout->addWidget(scroll, 1);

    // 底部按钮栏
    QHBoxLayout* btnLayout = new QHBoxLayout();
    btnLayout->setSpacing(16);

    m_backBtn = new QPushButton("← 返回", this);
    m_backBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #fbbf24; border: 1px solid #fbbf24;
            border-radius: 8px; padding: 10px 24px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #fbbf24; color: #0f172a; }
    )");
    connect(m_backBtn, &QPushButton::clicked, this, &ClozePanel::returnFromCloze);
    btnLayout->addWidget(m_backBtn);

    m_prevBtn = new QPushButton("← 上一页", this);
    m_prevBtn->setEnabled(false);
    m_prevBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #94a3b8; border: 1px solid #334155;
            border-radius: 8px; padding: 10px 24px; font-size: 14px;
        }
        QPushButton:enabled:hover { color: #38bdf8; border-color: #38bdf8; }
        QPushButton:disabled { color: #475569; }
    )");
    connect(m_prevBtn, &QPushButton::clicked, this, &ClozePanel::onPrevPage);
    btnLayout->addWidget(m_prevBtn);

    m_checkBtn = new QPushButton("检查答案", this);
    m_checkBtn->setStyleSheet(R"(
        QPushButton {
            background: #0f172a; color: #34d399; border: 2px solid #34d399;
            border-radius: 10px; padding: 10px 32px; font-size: 14px; font-weight: bold;
        }
        QPushButton:hover { background: #34d399; color: #0f172a; }
    )");
    connect(m_checkBtn, &QPushButton::clicked, this, &ClozePanel::onCheckPage);
    btnLayout->addWidget(m_checkBtn);

    m_nextBtn = new QPushButton("下一页 →", this);
    m_nextBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #94a3b8; border: 1px solid #334155;
            border-radius: 8px; padding: 10px 24px; font-size: 14px;
        }
        QPushButton:enabled:hover { color: #38bdf8; border-color: #38bdf8; }
        QPushButton:disabled { color: #475569; }
    )");
    connect(m_nextBtn, &QPushButton::clicked, this, &ClozePanel::onNextPage);
    btnLayout->addWidget(m_nextBtn);

    mainLayout->addLayout(btnLayout);
}

void ClozePanel::startCloze(const QVector<WordEntry>& entries)
{
    // 保存卡组单词列表
    m_clozeWords.clear();
    for (const WordEntry& e : entries)
        m_clozeWords.append(e.word);

    // 乱序排列
    QVector<WordEntry> shuffled = entries;
    std::shuffle(shuffled.begin(), shuffled.end(),
                 std::default_random_engine(std::random_device{}()));
    m_viewWordsBtn->setVisible(true);
    rebuildItems(shuffled);
    m_currentPage = 0;
    m_totalCorrect = 0;
    m_totalAnswered = 0;
    showPage(0);
}

void ClozePanel::rebuildItems(const QVector<WordEntry>& entries)
{
    m_items.clear();
    for (const WordEntry& entry : entries) {
        ClozeItem item;
        item.word = entry.word;

        // 使用例句或创建简单句子
        QString sentence;
        if (!entry.example.isEmpty()) {
            sentence = entry.example;
        } else {
            sentence = "The word is \"" + entry.word + "\".";
        }

        item.sentenceWithBlank = makeClozeSentence(sentence, entry.word);

        // 安全检测：若单词未出现在例句中（AI 生成偏离），使用释义兜底
        int blankPos = item.sentenceWithBlank.indexOf("____");
        if (blankPos < 0) {
            QString fallback = entry.word + " — " + entry.meaning;
            item.sentenceWithBlank = makeClozeSentence(fallback, entry.word);
            blankPos = item.sentenceWithBlank.indexOf("____");
        }

        // 在 ____ 处拆分为 prefix / suffix
        if (blankPos >= 0) {
            item.sentencePrefix = item.sentenceWithBlank.left(blankPos);
            item.sentenceSuffix = item.sentenceWithBlank.mid(blankPos + 4);
        } else {
            // 最终兜底（极罕见情况）
            item.sentenceWithBlank = "______";
            item.sentencePrefix = "";
            item.sentenceSuffix = "";
        }

        m_items.append(item);
    }
}

QString ClozePanel::makeClozeSentence(const QString& sentence, const QString& word)
{
    // 用正则替换首个完整匹配的单词为 ____（不区分大小写）
    QRegularExpression re("\\b" + QRegularExpression::escape(word) + "\\b",
                          QRegularExpression::CaseInsensitiveOption);
    QRegularExpressionMatch match = re.match(sentence);
    if (match.hasMatch()) {
        QString result = sentence;
        result.replace(match.capturedStart(), match.capturedLength(), "____");
        return result;
    }
    return sentence;
}

void ClozePanel::showPage(int pageIndex)
{
    // 清除旧内容
    QLayoutItem* child;
    while ((child = m_pageLayout->takeAt(0)) != nullptr) {
        if (child->widget())
            child->widget()->deleteLater();
        delete child;
    }

    int totalPages = (m_items.size() + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;
    if (totalPages == 0) totalPages = 1;

    int start = pageIndex * ITEMS_PER_PAGE;
    int end = qMin(start + ITEMS_PER_PAGE, m_items.size());

    m_progressLabel->setText(QString("第 %1/%2 页").arg(pageIndex + 1).arg(totalPages));
    m_scoreLabel->setText(QString("正确: %1/%2").arg(m_totalCorrect).arg(m_totalAnswered));

    m_prevBtn->setEnabled(pageIndex > 0);
    m_nextBtn->setEnabled(pageIndex < totalPages - 1);

    if (m_items.isEmpty()) {
        QLabel* empty = new QLabel("没有可用的单词", m_pageContainer);
        empty->setStyleSheet("font-size: 14px; color: #475569; border: none; padding: 40px;");
        empty->setAlignment(Qt::AlignCenter);
        m_pageLayout->addWidget(empty);
        m_checkBtn->setEnabled(false);
        return;
    }

    m_checkBtn->setEnabled(true);

    for (int i = start; i < end; ++i) {
        ClozeItem& item = m_items[i];

        QFrame* card = new QFrame(m_pageContainer);
        card->setStyleSheet(R"(
            QFrame {
                background: #1e293b; border-radius: 12px;
                border: 1px solid #334155;
            }
        )");

        QVBoxLayout* cardLayout = new QVBoxLayout(card);
        cardLayout->setSpacing(8);
        cardLayout->setContentsMargins(20, 16, 20, 16);

        // 整句行：序号 + 前文 + 输入框 + 后文 + 结果
        QHBoxLayout* sentenceRow = new QHBoxLayout();
        sentenceRow->setSpacing(4);
        sentenceRow->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        QString fontStyle = "font-size: 15px; color: #e2e8f0; border: none;";

        // 序号
        QLabel* numLabel = new QLabel(QString("%1. ").arg(i + 1), card);
        numLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #fbbf24; border: none;");
        sentenceRow->addWidget(numLabel);

        QLabel* prefixLabel = new QLabel(item.sentencePrefix, card);
        prefixLabel->setStyleSheet(fontStyle);
        prefixLabel->setWordWrap(false);
        sentenceRow->addWidget(prefixLabel);

        // 内联输入框（下划线样式）
        int inputWidth = qMax(60, item.word.length() * 12);
        QLineEdit* inputField = new QLineEdit(card);
        inputField->setFixedWidth(inputWidth);
        inputField->setMaxLength(item.word.length() + 4);
        inputField->setAlignment(Qt::AlignCenter);
        inputField->setStyleSheet(R"(
            QLineEdit {
                background: transparent; border: none;
                border-bottom: 2px solid #38bdf8;
                color: #e2e8f0; font-size: 15px; padding: 0px;
            }
            QLineEdit:focus { border-bottom: 2px solid #fbbf24; }
        )");
        inputField->setFixedHeight(28);
        item.inputField = inputField;
        sentenceRow->addWidget(inputField);

        QLabel* suffixLabel = new QLabel(item.sentenceSuffix, card);
        suffixLabel->setStyleSheet(fontStyle);
        suffixLabel->setWordWrap(false);
        sentenceRow->addWidget(suffixLabel);

        if (item.answered) {
            inputField->setText(item.userAnswer);
            inputField->setReadOnly(true);
            if (item.correct) {
                inputField->setStyleSheet(R"(
                    QLineEdit {
                        background: transparent; border: none;
                        border-bottom: 2px solid #34d399;
                        color: #34d399; font-size: 15px; padding: 0px; font-weight: bold;
                    }
                )");
            } else {
                inputField->setStyleSheet(R"(
                    QLineEdit {
                        background: transparent; border: none;
                        border-bottom: 2px solid #f87171;
                        color: #f87171; font-size: 15px; padding: 0px; font-weight: bold;
                    }
                )");
            }
        }

        QLabel* resultLabel = new QLabel("", card);
        resultLabel->setStyleSheet("font-size: 13px; font-weight: bold; border: none; margin-left: 8px;");
        if (item.answered) {
            if (item.correct) {
                resultLabel->setText("✓ 正确");
                resultLabel->setStyleSheet("font-size: 13px; font-weight: bold; color: #34d399; border: none; margin-left: 8px;");
            } else {
                resultLabel->setText(QString("✗ %1").arg(item.word));
                resultLabel->setStyleSheet("font-size: 13px; font-weight: bold; color: #f87171; border: none; margin-left: 8px;");
            }
        }
        item.resultLabel = resultLabel;
        sentenceRow->addWidget(resultLabel);

        sentenceRow->addStretch();
        cardLayout->addLayout(sentenceRow);

        m_pageLayout->addWidget(card);
    }

    m_pageLayout->addStretch();
}

void ClozePanel::onCheckPage()
{
    int start = m_currentPage * ITEMS_PER_PAGE;
    int end = qMin(start + ITEMS_PER_PAGE, m_items.size());

    for (int i = start; i < end; ++i) {
        ClozeItem& item = m_items[i];
        if (item.answered) continue;

        QString answer = item.inputField->text().trimmed();
        item.userAnswer = answer;
        item.answered = true;

        // 不区分大小写比较
        if (answer.compare(item.word, Qt::CaseInsensitive) == 0) {
            item.correct = true;
            m_totalCorrect++;
        } else {
            item.correct = false;
        }
        m_totalAnswered++;

        item.inputField->setReadOnly(true);
        if (item.correct) {
            item.inputField->setStyleSheet(R"(
                QLineEdit {
                    background: transparent; border: none;
                    border-bottom: 2px solid #34d399;
                    color: #34d399; font-size: 15px; padding: 0px; font-weight: bold;
                }
            )");
            item.resultLabel->setText("✓ 正确");
            item.resultLabel->setStyleSheet("font-size: 13px; font-weight: bold; color: #34d399; border: none; margin-left: 8px;");
        } else {
            item.inputField->setStyleSheet(R"(
                QLineEdit {
                    background: transparent; border: none;
                    border-bottom: 2px solid #f87171;
                    color: #f87171; font-size: 15px; padding: 0px; font-weight: bold;
                }
            )");
            item.resultLabel->setText(QString("✗ %1").arg(item.word));
            item.resultLabel->setStyleSheet("font-size: 13px; font-weight: bold; color: #f87171; border: none; margin-left: 8px;");
        }
    }

    m_scoreLabel->setText(QString("正确: %1/%2").arg(m_totalCorrect).arg(m_totalAnswered));

    // 检查是否全部完成
    if (m_totalAnswered == m_items.size()) {
        QMessageBox::information(this, "完成",
            QString("完型检测完成！\n正确: %1/%2 (%3%)")
                .arg(m_totalCorrect)
                .arg(m_totalAnswered)
                .arg(m_totalAnswered > 0 ? 100 * m_totalCorrect / m_totalAnswered : 0));
        emit clozeFinished();
    }
}

void ClozePanel::onNextPage()
{
    int totalPages = (m_items.size() + ITEMS_PER_PAGE - 1) / ITEMS_PER_PAGE;
    if (m_currentPage < totalPages - 1) {
        m_currentPage++;
        showPage(m_currentPage);
    }
}

void ClozePanel::onPrevPage()
{
    if (m_currentPage > 0) {
        m_currentPage--;
        showPage(m_currentPage);
    }
}

void ClozePanel::onViewWords()
{
    if (m_clozeWords.isEmpty()) return;

    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("卡组单词");
    dialog->setFixedSize(360, 400);
    dialog->setStyleSheet("background: #0f172a; color: #e2e8f0;");

    QVBoxLayout* layout = new QVBoxLayout(dialog);
    layout->setSpacing(8);
    layout->setContentsMargins(20, 20, 20, 20);

    QLabel* title = new QLabel(QString("当前卡组单词  (%1 个)").arg(m_clozeWords.size()), dialog);
    title->setStyleSheet("font-size: 16px; font-weight: bold; color: #fbbf24; border: none; padding-bottom: 8px;");
    layout->addWidget(title);

    QScrollArea* scroll = new QScrollArea(dialog);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("background: transparent; border: none;");

    QWidget* listContainer = new QWidget(scroll);
    QVBoxLayout* listLayout = new QVBoxLayout(listContainer);
    listLayout->setSpacing(4);
    listLayout->setContentsMargins(0, 0, 0, 0);

    for (const QString& w : m_clozeWords) {
        QFrame* row = new QFrame(listContainer);
        row->setStyleSheet("background: #1e293b; border-radius: 8px; border: 1px solid #334155;");
        row->setFixedHeight(36);

        QHBoxLayout* rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(14, 0, 14, 0);
        QLabel* wordLabel = new QLabel(w, row);
        wordLabel->setStyleSheet("font-size: 14px; color: #f87171; background: transparent; border: none;");
        rowLayout->addWidget(wordLabel);
        rowLayout->addStretch();

        listLayout->addWidget(row);
    }
    listLayout->addStretch();
    scroll->setWidget(listContainer);
    layout->addWidget(scroll, 1);

    QPushButton* closeBtn = new QPushButton("关闭", dialog);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #94a3b8; border: 1px solid #334155;
            border-radius: 8px; padding: 8px 20px; font-size: 13px;
        }
        QPushButton:hover { color: #38bdf8; border-color: #38bdf8; }
    )");
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::accept);
    layout->addWidget(closeBtn, 0, Qt::AlignCenter);

    dialog->exec();
    dialog->deleteLater();
}
