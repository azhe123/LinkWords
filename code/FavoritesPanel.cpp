#include "FavoritesPanel.h"
#include "BackendManager.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QMouseEvent>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMessageBox>
#include <QGraphicsDropShadowEffect>
#include <QGraphicsOpacityEffect>
#include <QPainter>
#include <QPainterPath>
#include <QApplication>
#include <QMenu>
#include <QAction>
#include <QDateTime>
#include <algorithm>
#include <functional>

// ========== DeckCard ==========
DeckCard::DeckCard(const QString& deckName, int wordCount, bool selected, QWidget* parent)
    : QFrame(parent), m_deckName(deckName), m_wordCount(wordCount), m_selected(selected)
{
    setFixedSize(280, 140);
    setFrameShape(QFrame::NoFrame);
    setCursor(Qt::PointingHandCursor);
    setAcceptDrops(true);

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(8);
    mainLayout->setContentsMargins(20, 16, 20, 16);

    QLabel* nameLabel = new QLabel(deckName, this);
    nameLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #f87171; background: transparent; border: none;");
    mainLayout->addWidget(nameLabel);

    QLabel* countLabel = new QLabel(QString("%1 个单词").arg(wordCount), this);
    countLabel->setStyleSheet("font-size: 13px; color: #94a3b8; background: transparent; border: none;");
    mainLayout->addWidget(countLabel);

    mainLayout->addStretch();
}

void DeckCard::setSelected(bool sel)
{
    m_selected = sel;
    update();
}

void DeckCard::setDragHover(bool hover)
{
    if (m_dragHover != hover) {
        m_dragHover = hover;
        update();
    }
}

void DeckCard::mousePressEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        m_dragStartPos = event->pos();
        m_dragStarted = false;
    }
    QFrame::mousePressEvent(event);
}

void DeckCard::mouseReleaseEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton && !m_dragStarted) {
        emit clicked(m_deckName);
    }
    QFrame::mouseReleaseEvent(event);
}

void DeckCard::mouseMoveEvent(QMouseEvent* event)
{
    if (!(event->buttons() & Qt::LeftButton))
        return;
    if ((event->pos() - m_dragStartPos).manhattanLength() < 10)
        return;

    m_dragStarted = true;

    QDrag* drag = new QDrag(this);
    QMimeData* mimeData = new QMimeData();
    mimeData->setText("deck:" + m_deckName);
    drag->setMimeData(mimeData);

    // 直接抓取卡牌完整外观作为拖动图像
    QPixmap cardPixmap = grab();
    drag->setPixmap(cardPixmap);
    drag->setHotSpot(event->pos());

    // 用透明效果隐藏原卡牌，但保留布局空间（其他卡组不会移位）
    QGraphicsOpacityEffect* eff = new QGraphicsOpacityEffect(this);
    setGraphicsEffect(eff);
    eff->setOpacity(0.0);

    Qt::DropAction result = drag->exec(Qt::MoveAction);

    // 如果拖放失败（未合并），恢复卡牌；成功则由 rebuildCards 清理
    if (result == Qt::IgnoreAction) {
        setGraphicsEffect(nullptr);
    }
}

void DeckCard::mouseDoubleClickEvent(QMouseEvent* event)
{
    if (event->button() == Qt::LeftButton) {
        emit doubleClicked(m_deckName);
    }
    QFrame::mouseDoubleClickEvent(event);
}

void DeckCard::dragEnterEvent(QDragEnterEvent* event)
{
    if (event->mimeData()->hasText() && event->mimeData()->text().startsWith("deck:")) {
        QString srcDeck = event->mimeData()->text().mid(5);
        if (srcDeck != m_deckName) {
            event->acceptProposedAction();
            setDragHover(true);
            return;
        }
    }
    event->ignore();
}

void DeckCard::dragMoveEvent(QDragMoveEvent* event)
{
    if (event->mimeData()->hasText() && event->mimeData()->text().startsWith("deck:")) {
        event->acceptProposedAction();
    }
}

void DeckCard::dragLeaveEvent(QDragLeaveEvent* event)
{
    setDragHover(false);
    QFrame::dragLeaveEvent(event);
}

void DeckCard::dropEvent(QDropEvent* event)
{
    setDragHover(false);
    if (event->mimeData()->hasText() && event->mimeData()->text().startsWith("deck:")) {
        QString srcDeck = event->mimeData()->text().mid(5);
        if (srcDeck != m_deckName) {
            emit deckDropped(srcDeck, m_deckName);
            event->acceptProposedAction();
            return;
        }
    }
    event->ignore();
}

void DeckCard::paintEvent(QPaintEvent*)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    QColor bgColor = m_dragHover ? QColor("#1a3a5c") :
                     m_selected ? QColor("#1a3a5c") : QColor("#1e293b");
    QColor borderColor = m_dragHover ? QColor("#fbbf24") :
                         m_selected ? QColor("#38bdf8") : QColor("#334155");
    int borderW = (m_dragHover || m_selected) ? 2 : 1;

    // 拖拽悬停发光效果
    if (m_dragHover) {
        painter.setBrush(QColor(251, 191, 36, 30));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(2, 2, width() - 4, height() - 4, 16, 16);
    } else if (m_selected) {
        painter.setBrush(QColor(56, 189, 248, 30));
        painter.setPen(Qt::NoPen);
        painter.drawRoundedRect(2, 2, width() - 4, height() - 4, 16, 16);
    }

    painter.setBrush(bgColor);
    painter.setPen(QPen(borderColor, borderW));
    painter.drawRoundedRect(0, 0, width(), height(), 16, 16);

    // 选中勾选标记
    if (m_selected) {
        painter.setPen(QPen(QColor("#34d399"), 3));
        painter.setBrush(Qt::NoBrush);
        QPainterPath checkPath;
        checkPath.moveTo(width() - 32, 18);
        checkPath.lineTo(width() - 26, 30);
        checkPath.lineTo(width() - 14, 12);
        painter.drawPath(checkPath);
    }
}

void DeckCard::contextMenuEvent(QContextMenuEvent* event)
{
    emit contextMenuRequested(m_deckName, event->globalPos());
    QFrame::contextMenuEvent(event);
}

// ========== FavoritesPanel ==========
FavoritesPanel::FavoritesPanel(QWidget* parent) : QWidget(parent)
{
    setupUI();
}

void FavoritesPanel::setupUI()
{
    setStyleSheet("background: #0f172a;");

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(30, 30, 30, 30);

    // 标题行：标题 + 清空选择
    QHBoxLayout* titleLayout = new QHBoxLayout();
    QLabel* title = new QLabel("我的收藏卡组", this);
    title->setStyleSheet("font-size: 24px; font-weight: bold; color: #fbbf24; border: none;");
    titleLayout->addWidget(title);
    titleLayout->addStretch();

    m_clearBtn = new QPushButton("清空选择", this);
    m_clearBtn->setStyleSheet(R"(
        QPushButton {
            background: transparent; color: #64748b; border: 1px solid #475569;
            border-radius: 8px; padding: 6px 14px; font-size: 12px;
        }
        QPushButton:hover { color: #f87171; border-color: #f87171; }
    )");
    m_clearBtn->setVisible(false);
    connect(m_clearBtn, &QPushButton::clicked, this, &FavoritesPanel::onClearSelection);
    titleLayout->addWidget(m_clearBtn);

    mainLayout->addLayout(titleLayout);

    // 操作按钮栏
    QHBoxLayout* actionLayout = new QHBoxLayout();
    actionLayout->setSpacing(12);

    m_studyBtn = new QPushButton("📖 背诵", this);
    m_studyBtn->setEnabled(false);
    m_studyBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #475569; border: 1px solid #334155;
            border-radius: 10px; padding: 10px 28px; font-size: 14px; font-weight: bold;
        }
        QPushButton:enabled { background: #0f172a; color: #34d399; border: 2px solid #34d399; }
        QPushButton:enabled:hover { background: #34d399; color: #0f172a; }
    )");
    connect(m_studyBtn, &QPushButton::clicked, this, &FavoritesPanel::onStudyClicked);
    actionLayout->addWidget(m_studyBtn);

    m_clozeBtn = new QPushButton("📝 完型检测", this);
    m_clozeBtn->setEnabled(false);
    m_clozeBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #475569; border: 1px solid #334155;
            border-radius: 10px; padding: 10px 28px; font-size: 14px; font-weight: bold;
        }
        QPushButton:enabled { background: #0f172a; color: #38bdf8; border: 2px solid #38bdf8; }
        QPushButton:enabled:hover { background: #38bdf8; color: #0f172a; }
    )");
    connect(m_clozeBtn, &QPushButton::clicked, this, &FavoritesPanel::onClozeClicked);
    actionLayout->addWidget(m_clozeBtn);

    actionLayout->addStretch();
    mainLayout->addLayout(actionLayout);

    QLabel* hint = new QLabel("单击卡组可选择（多选），双击查看单词详情，拖拽到其他卡组可合并，右键卡组可置顶或删除", this);
    hint->setStyleSheet("font-size: 12px; color: #475569; border: none;");
    mainLayout->addWidget(hint);

    // 滚动区域
    QScrollArea* scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("background: transparent; border: none;");
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_decksContainer = new QWidget();
    m_decksContainer->setStyleSheet("background: transparent;");
    m_mainDeckLayout = new QVBoxLayout(m_decksContainer);
    m_mainDeckLayout->setSpacing(12);
    m_mainDeckLayout->setAlignment(Qt::AlignTop);
    m_mainDeckLayout->setContentsMargins(0, 0, 0, 0);

    m_emptyHint = new QLabel("还没有收藏单词\n在查询页面点击卡片上的星标即可收藏", m_decksContainer);
    m_emptyHint->setStyleSheet("font-size: 14px; color: #475569; border: none; padding: 40px;");
    m_emptyHint->setAlignment(Qt::AlignCenter);

    scroll->setWidget(m_decksContainer);
    mainLayout->addWidget(scroll, 1);
}

void FavoritesPanel::loadDecks(const QMap<QString, QStringList>& decks)
{
    m_decks = decks;
    m_selectedDecks.clear();

    // 为新卡组设置默认时间戳
    qint64 now = QDateTime::currentSecsSinceEpoch();
    for (auto it = m_decks.begin(); it != m_decks.end(); ++it) {
        if (!m_deckMeta.contains(it.key())) {
            m_deckMeta[it.key()] = DeckMeta{now, false};
        }
    }

    rebuildCards();
    updateActionButtons();
}

void FavoritesPanel::rebuildCards()
{
    // 递归清理所有子布局中的控件（解决旧卡牌残留问题）
    std::function<void(QLayout*)> clearLayout = [this, &clearLayout](QLayout* layout) {
        while (QLayoutItem* item = layout->takeAt(0)) {
            if (item->layout())
                clearLayout(item->layout());
            if (item->widget() && item->widget() != m_emptyHint)
                item->widget()->deleteLater();
            delete item;
        }
    };
    clearLayout(m_mainDeckLayout);

    if (m_decks.isEmpty()) {
        m_mainDeckLayout->addWidget(m_emptyHint);
        return;
    }

    // 排序：置顶在前（按时间降序），未置顶在后（按时间降序）
    QStringList sortedKeys = m_decks.keys();
    std::sort(sortedKeys.begin(), sortedKeys.end(), [this](const QString& a, const QString& b) {
        DeckMeta metaA = m_deckMeta.value(a, DeckMeta{0, false});
        DeckMeta metaB = m_deckMeta.value(b, DeckMeta{0, false});
        if (metaA.pinned != metaB.pinned)
            return metaA.pinned > metaB.pinned;
        return metaA.timestamp > metaB.timestamp;
    });

    // 网格排列：每行最多 GRID_COLS 个
    QHBoxLayout* rowLayout = nullptr;
    int col = 0;
    for (const QString& key : sortedKeys) {
        if (col == 0) {
            rowLayout = new QHBoxLayout();
            rowLayout->setSpacing(16);
            m_mainDeckLayout->addLayout(rowLayout);
        }

        bool selected = m_selectedDecks.contains(key);
        DeckCard* card = new DeckCard(key, m_decks[key].size(), selected, m_decksContainer);
        connect(card, &DeckCard::clicked, this, &FavoritesPanel::onDeckClicked);
        connect(card, &DeckCard::doubleClicked, this, &FavoritesPanel::onDeckDoubleClicked);
        connect(card, &DeckCard::deckDropped, this, &FavoritesPanel::onDeckDropped);
        connect(card, &DeckCard::contextMenuRequested, this, &FavoritesPanel::onDeckContextMenu);
        rowLayout->addWidget(card);

        col++;
        if (col >= GRID_COLS) {
            rowLayout->addStretch();
            col = 0;
        }
    }
    // 最后一行补齐
    if (rowLayout && col > 0)
        rowLayout->addStretch();

    m_mainDeckLayout->addStretch();
}

void FavoritesPanel::onDeckClicked(const QString& deckName)
{
    if (m_selectedDecks.contains(deckName))
        m_selectedDecks.remove(deckName);
    else
        m_selectedDecks.insert(deckName);

    rebuildCards();
    updateActionButtons();
}

void FavoritesPanel::onDeckDoubleClicked(const QString& deckName)
{
    if (!m_decks.contains(deckName)) return;

    QStringList words = m_decks[deckName];
    if (words.isEmpty()) return;

    // 创建单词详情对话框
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("卡组: " + deckName);
    dialog->setFixedSize(450, 500);
    dialog->setStyleSheet("background: #0f172a; color: #e2e8f0;");

    QVBoxLayout* dlgLayout = new QVBoxLayout(dialog);
    dlgLayout->setSpacing(8);
    dlgLayout->setContentsMargins(20, 20, 20, 20);

    QLabel* dlgTitle = new QLabel(QString("卡组: %1  (%2 个单词)").arg(deckName).arg(words.size()), dialog);
    dlgTitle->setStyleSheet("font-size: 16px; font-weight: bold; color: #fbbf24; border: none; padding-bottom: 8px;");
    dlgLayout->addWidget(dlgTitle);

    QScrollArea* scroll = new QScrollArea(dialog);
    scroll->setWidgetResizable(true);
    scroll->setStyleSheet("background: transparent; border: none;");
    QWidget* listContainer = new QWidget(scroll);
    QVBoxLayout* listLayout = new QVBoxLayout(listContainer);
    listLayout->setSpacing(4);
    listLayout->setContentsMargins(0, 0, 0, 0);

    for (const QString& w : words) {
        QFrame* row = new QFrame(listContainer);
        row->setStyleSheet("background: #1e293b; border-radius: 8px; border: 1px solid #334155;");
        row->setFixedHeight(44);

        QHBoxLayout* rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(16, 0, 12, 0);
        rowLayout->setSpacing(8);

        QLabel* wordLabel = new QLabel(w, row);
        wordLabel->setStyleSheet("font-size: 14px; color: #e2e8f0; background: transparent; border: none;");
        rowLayout->addWidget(wordLabel, 1);

        // 搜索按钮
        QPushButton* searchBtn = new QPushButton("🔍", row);
        searchBtn->setFixedSize(32, 32);
        searchBtn->setToolTip("搜索该单词");
        searchBtn->setStyleSheet(R"(
            QPushButton {
                background: #0f172a; color: #38bdf8; border: 2px solid #38bdf8;
                border-radius: 16px; font-size: 14px;
            }
            QPushButton:hover { background: #38bdf8; color: #0f172a; }
        )");
        connect(searchBtn, &QPushButton::clicked, this, [this, dialog, w]() {
            dialog->accept();
            emit searchRequested(w);
        });

        // 删除按钮
        QPushButton* deleteBtn = new QPushButton("✗", row);
        deleteBtn->setFixedSize(32, 32);
        deleteBtn->setToolTip("标记为已学会并删除");
        deleteBtn->setStyleSheet(R"(
            QPushButton {
                background: #0f172a; color: #f87171; border: 2px solid #f87171;
                border-radius: 16px; font-size: 14px; font-weight: bold;
            }
            QPushButton:hover { background: #f87171; color: #0f172a; }
        )");
        connect(deleteBtn, &QPushButton::clicked, this, [this, dialog, deckName, w]() {
            QMessageBox msgBox(dialog);
            msgBox.setWindowTitle("确认删除");
            msgBox.setText(QString("确定要将「%1」标记为已学会并从卡组中删除吗？").arg(w));
            msgBox.setIcon(QMessageBox::Question);
            msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
            msgBox.setStyleSheet(R"(
                QMessageBox { background: #0f172a; color: #e2e8f0; }
                QLabel { color: #e2e8f0; font-size: 13px; }
                QPushButton { color: #ffffff; background: #1e293b; border: 1px solid #334155;
                    border-radius: 6px; padding: 6px 20px; font-size: 13px; min-width: 60px; }
                QPushButton:hover { background: #334155; border-color: #38bdf8; }
            )");
            QMessageBox::StandardButton reply = static_cast<QMessageBox::StandardButton>(msgBox.exec());
            if (reply == QMessageBox::Yes) {
                m_decks[deckName].removeAll(w);
                if (m_decks[deckName].isEmpty()) {
                    m_decks.remove(deckName);
                    m_deckMeta.remove(deckName);  // 清理空卡组元数据
                }
                emit decksChanged(m_decks);
                dialog->accept();
            }
        });

        rowLayout->addWidget(searchBtn);
        rowLayout->addWidget(deleteBtn);
        listLayout->addWidget(row);
    }

    listLayout->addStretch();
    scroll->setWidget(listContainer);
    dlgLayout->addWidget(scroll, 1);

    QPushButton* closeBtn = new QPushButton("关闭", dialog);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background: #1e293b; color: #94a3b8; border: 1px solid #334155;
            border-radius: 8px; padding: 8px 20px; font-size: 13px;
        }
        QPushButton:hover { color: #38bdf8; border-color: #38bdf8; }
    )");
    connect(closeBtn, &QPushButton::clicked, dialog, &QDialog::accept);
    dlgLayout->addWidget(closeBtn, 0, Qt::AlignCenter);

    dialog->exec();
    dialog->deleteLater();
}

void FavoritesPanel::onDeckDropped(const QString& sourceDeck, const QString& targetDeck)
{
    if (!m_decks.contains(sourceDeck) || !m_decks.contains(targetDeck))
        return;
    if (sourceDeck == targetDeck) return;

    QMessageBox msgBox(this);
    msgBox.setWindowTitle("确认合并");
    msgBox.setText(QString("确认是否合并两个卡组？\n将「%1」(%2 词) 合并到「%3」(%4 词)")
        .arg(sourceDeck).arg(m_decks[sourceDeck].size())
        .arg(targetDeck).arg(m_decks[targetDeck].size()));
    msgBox.setIcon(QMessageBox::Question);
    msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
    msgBox.setDefaultButton(QMessageBox::No);
    msgBox.setStyleSheet(R"(
        QMessageBox { background: #0f172a; color: #e2e8f0; }
        QLabel { color: #e2e8f0; font-size: 13px; }
        QPushButton {
            color: #ffffff; background: #1e293b; border: 1px solid #334155;
            border-radius: 6px; padding: 6px 20px; font-size: 13px; min-width: 60px;
        }
        QPushButton:hover { background: #334155; border-color: #38bdf8; }
    )");
    QMessageBox::StandardButton reply = static_cast<QMessageBox::StandardButton>(msgBox.exec());

    if (reply == QMessageBox::Yes) {
        // 合并源卡组到目标卡组（去重）
        QStringList merged = m_decks[targetDeck];
        for (const QString& w : m_decks[sourceDeck]) {
            if (!merged.contains(w))
                merged.append(w);
        }
        m_decks[targetDeck] = merged;
        m_decks.remove(sourceDeck);
        m_deckMeta.remove(sourceDeck);  // 清理被合并卡组的元数据
        m_selectedDecks.clear();
        emit decksChanged(m_decks);
        rebuildCards();
        updateActionButtons();
    } else {
        // 取消也要重建，恢复被拖拽隐藏的源卡组
        rebuildCards();
        updateActionButtons();
    }
}

void FavoritesPanel::onClearSelection()
{
    m_selectedDecks.clear();
    rebuildCards();
    updateActionButtons();
}

void FavoritesPanel::onStudyClicked()
{
    if (m_selectedDecks.isEmpty()) return;

    QStringList allWords;
    for (const QString& name : m_selectedDecks) {
        if (m_decks.contains(name))
            allWords.append(m_decks[name]);
    }
    allWords.removeDuplicates();
    if (!allWords.isEmpty())
        emit startStudy(allWords);
}

void FavoritesPanel::onClozeClicked()
{
    if (m_selectedDecks.isEmpty()) return;

    QStringList allWords;
    for (const QString& name : m_selectedDecks) {
        if (m_decks.contains(name))
            allWords.append(m_decks[name]);
    }
    allWords.removeDuplicates();
    if (!allWords.isEmpty())
        emit startCloze(allWords);
}

void FavoritesPanel::setDeckMeta(const QMap<QString, DeckMeta>& meta)
{
    m_deckMeta = meta;
    // 为没有元数据的卡组设置默认时间戳
    qint64 now = QDateTime::currentSecsSinceEpoch();
    for (auto it = m_decks.begin(); it != m_decks.end(); ++it) {
        if (!m_deckMeta.contains(it.key())) {
            m_deckMeta[it.key()] = DeckMeta{now, false};
        }
    }
}

void FavoritesPanel::onDeckContextMenu(const QString& deckName, const QPoint& globalPos)
{
    DeckMeta& meta = m_deckMeta[deckName];
    QMenu menu(this);
    menu.setStyleSheet(R"(
        QMenu { background: #1e293b; color: #e2e8f0; border: 1px solid #334155; padding: 4px; }
        QMenu::item { padding: 8px 24px; border-radius: 4px; }
        QMenu::item:selected { background: #334155; color: #38bdf8; }
    )");

    if (meta.pinned) {
        QAction* unpinAction = menu.addAction("取消置顶");
        connect(unpinAction, &QAction::triggered, this, [this, deckName]() {
            m_deckMeta[deckName].pinned = false;
            rebuildCards();
        });
    } else {
        QAction* pinAction = menu.addAction("置顶");
        connect(pinAction, &QAction::triggered, this, [this, deckName]() {
            m_deckMeta[deckName].pinned = true;
            m_deckMeta[deckName].timestamp = QDateTime::currentSecsSinceEpoch();
            rebuildCards();
        });
    }

    menu.addSeparator();

    QAction* deleteAction = menu.addAction("删除卡组");
    connect(deleteAction, &QAction::triggered, this, [this, deckName]() {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("确认删除");
        msgBox.setText(QString("确定要删除卡组「%1」吗？\n此操作不可撤销。").arg(deckName));
        msgBox.setIcon(QMessageBox::Question);
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::No);
        msgBox.setStyleSheet(R"(
            QMessageBox { background: #0f172a; color: #e2e8f0; }
            QLabel { color: #e2e8f0; font-size: 13px; }
            QPushButton { color: #ffffff; background: #1e293b; border: 1px solid #334155;
                border-radius: 6px; padding: 6px 20px; font-size: 13px; min-width: 60px; }
            QPushButton:hover { background: #334155; border-color: #38bdf8; }
        )");
        QMessageBox::StandardButton reply = static_cast<QMessageBox::StandardButton>(msgBox.exec());
        if (reply != QMessageBox::Yes) return;

        m_decks.remove(deckName);
        m_deckMeta.remove(deckName);
        m_selectedDecks.remove(deckName);
        emit decksChanged(m_decks);
        rebuildCards();
        updateActionButtons();
    });

    menu.exec(globalPos);
}

void FavoritesPanel::updateActionButtons()
{
    bool hasSelection = !m_selectedDecks.isEmpty();
    m_studyBtn->setEnabled(hasSelection);
    m_clozeBtn->setEnabled(hasSelection);
    m_clearBtn->setVisible(hasSelection);
}
