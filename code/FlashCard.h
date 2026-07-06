#ifndef FLASHCARD_H
#define FLASHCARD_H

#include <QWidget>
#include <QPropertyAnimation>
#include <QPointF>
#include "WordEntry.h"

class FlashCard : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal flipProgress READ flipProgress WRITE setFlipProgress)
    Q_PROPERTY(qreal convergeProgress READ convergeProgress WRITE setConvergeProgress)

public:
    explicit FlashCard(QWidget* parent = nullptr);
    void setWordEntry(const WordEntry& entry, bool animate = true);
    void setAiExample(const QString& example, const QString& translation);

    qreal flipProgress() const { return m_flipProgress; }
    void setFlipProgress(qreal p);
    qreal convergeProgress() const { return m_convergeProgress; }
    void setConvergeProgress(qreal p);

signals:
    void favoriteClicked(bool isFav);
    void generateAiExample(const QString& word);
    void wordReady();   //  convergence animation finished

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;

private:
    void paintFront(QPainter& painter);
    void paintBack(QPainter& painter);

    WordEntry m_entry;
    bool m_isFavorite = false;
    bool m_showBack = false;
    QRect m_starRect;
    QRect m_flipRect;
    QRect m_aiBtnRect;
    QString m_aiExample;
    QString m_aiTranslation;

    // 3D flip animation
    qreal m_flipProgress = 0.0;   // 0.0 ~ 1.0
    QPropertyAnimation* m_flipAnim = nullptr;

    // Word convergence animation
    qreal m_convergeProgress = 1.0;  // 0.0 ~ 1.0, 1.0 = complete
    QPropertyAnimation* m_convergeAnim = nullptr;
    QPixmap m_cachedFront;
    QPixmap m_cachedBack;
    bool m_cacheValid = false;

    // Scrollable gloss
    qreal m_glossScrollOffset = 0;
    qreal m_glossMaxScroll = 0;
};

#endif // FLASHCARD_H
