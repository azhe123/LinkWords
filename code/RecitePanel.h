#ifndef RECITEPANEL_H
#define RECITEPANEL_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QTextEdit>
#include <QFrame>
#include <QVariantAnimation>
#include <QPixmap>
#include <QSet>
#include "WordEntry.h"

class RecitePanel : public QWidget
{
    Q_OBJECT

public:
    explicit RecitePanel(QWidget* parent = nullptr);
    void startRecite(const QVector<WordEntry>& deck);

signals:
    void reciteFinished();
    void returnToFavorites();

private slots:
    void onKnow();
    void onNotKnow();
    void showCard();
    void onFlipClicked();

private:
    void flipCard(QLabel* flipOverlay);

    QVector<WordEntry> m_deck;
    int m_currentIndex = 0;
    int m_correctCount = 0;
    int m_initialTotal = 0;
    bool m_showingAnswer = false;

    QLabel* m_wordLabel;
    QTextEdit* m_meaningEdit;
    QLabel* m_phoneticLabel;
    QLabel* m_progressLabel;
    QLabel* m_exampleLabel;
    QPushButton* m_knowBtn;
    QPushButton* m_notKnowBtn;
    QPushButton* m_flipBtn;
    QPushButton* m_returnBtn;

    int m_firstCorrectCount = 0;
    QSet<QString> m_firstAttemptRecorded;

    // 3D flip animation
    QFrame* m_cardFrame;
    QVariantAnimation* m_flipAnim = nullptr;
    QPixmap m_frontPixmap;
    QPixmap m_backPixmap;
};

#endif
