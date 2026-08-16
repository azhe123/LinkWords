#ifndef FLASHCARD_H
#define FLASHCARD_H

#include <QWidget>
#include "WordEntry.h"

class FlashCard : public QWidget
{
    Q_OBJECT

public:
    explicit FlashCard(QWidget* parent = nullptr);
    void setWordEntry(const WordEntry& entry);

signals:
    void favoriteClicked(bool isFav);

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void paintEvent(QPaintEvent* event) override;

private:
    WordEntry m_entry;
    bool m_isFavorite = false;
    QRect m_starRect;
};

#endif // FLASHCARD_H
