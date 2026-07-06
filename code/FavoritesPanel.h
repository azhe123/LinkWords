#ifndef FAVORITESPANEL_H
#define FAVORITESPANEL_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QMap>
#include <QSet>
#include <QStringList>
#include <QPoint>
#include <QMimeData>
#include <QDrag>
#include "WordEntry.h"

class DeckCard : public QFrame
{
    Q_OBJECT

public:
    explicit DeckCard(const QString& deckName, int wordCount, bool selected,
                      QWidget* parent = nullptr);
    void setSelected(bool sel);
    bool isSelected() const { return m_selected; }
    QString deckName() const { return m_deckName; }
    void setDragHover(bool hover);

signals:
    void clicked(const QString& deckName);
    void doubleClicked(const QString& deckName);
    void deckDropped(const QString& sourceDeck, const QString& targetDeck);
    void contextMenuRequested(const QString& deckName, const QPoint& globalPos);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dragMoveEvent(QDragMoveEvent* event) override;
    void dragLeaveEvent(QDragLeaveEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void contextMenuEvent(QContextMenuEvent* event) override;

private:
    QString m_deckName;
    int m_wordCount;
    bool m_selected = false;
    bool m_dragHover = false;
    bool m_dragStarted = false;
    QPoint m_dragStartPos;
};

class FavoritesPanel : public QWidget
{
    Q_OBJECT

public:
    struct DeckMeta {
        qint64 timestamp = 0;
        bool pinned = false;
    };

    explicit FavoritesPanel(QWidget* parent = nullptr);
    void loadDecks(const QMap<QString, QStringList>& decks);
    void updateDecks(const QMap<QString, QStringList>& decks) { m_decks = decks; }
    void setDeckMeta(const QMap<QString, DeckMeta>& meta);
    const QMap<QString, DeckMeta>& deckMeta() const { return m_deckMeta; }

signals:
    void startStudy(const QStringList& words);
    void startCloze(const QStringList& words);
    void decksChanged(const QMap<QString, QStringList>& decks);
    void searchRequested(const QString& word);

private slots:
    void onDeckClicked(const QString& deckName);
    void onDeckDoubleClicked(const QString& deckName);
    void onDeckDropped(const QString& sourceDeck, const QString& targetDeck);
    void onDeckContextMenu(const QString& deckName, const QPoint& globalPos);
    void onClearSelection();
    void onStudyClicked();
    void onClozeClicked();

private:
    void setupUI();
    void rebuildCards();
    void updateActionButtons();
    static const int GRID_COLS = 3;

    QVBoxLayout* m_mainDeckLayout;
    QWidget* m_decksContainer;
    QMap<QString, QStringList> m_decks;
    QMap<QString, DeckMeta> m_deckMeta;
    QSet<QString> m_selectedDecks;

    QPushButton* m_clearBtn;
    QPushButton* m_studyBtn;
    QPushButton* m_clozeBtn;
    QLabel* m_emptyHint;
};

#endif
