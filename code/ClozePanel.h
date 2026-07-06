#ifndef CLOZEPANEL_H
#define CLOZEPANEL_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QVector>
#include "WordEntry.h"

class ClozePanel : public QWidget
{
    Q_OBJECT

public:
    explicit ClozePanel(QWidget* parent = nullptr);
    void startCloze(const QVector<WordEntry>& entries);

signals:
    void clozeFinished();
    void returnFromCloze();

private slots:
    void onCheckPage();
    void onNextPage();
    void onPrevPage();
    void onViewWords();

private:
    void setupUI();
    void showPage(int pageIndex);
    void rebuildItems(const QVector<WordEntry>& entries);
    QString makeClozeSentence(const QString& sentence, const QString& word);

    struct ClozeItem {
        QString word;
        QString sentenceWithBlank;  // 句子中单词替换为 ____
        QString sentencePrefix;     // ____ 前的文本
        QString sentenceSuffix;     // ____ 后的文本
        bool answered = false;
        bool correct = false;
        QString userAnswer;
        QLineEdit* inputField = nullptr;
        QLabel* resultLabel = nullptr;
    };

    QVector<ClozeItem> m_items;
    QStringList m_clozeWords;
    int m_currentPage = 0;
    int m_totalCorrect = 0;
    int m_totalAnswered = 0;

    static const int ITEMS_PER_PAGE = 5;

    // UI elements
    QLabel* m_titleLabel;
    QLabel* m_progressLabel;
    QLabel* m_scoreLabel;
    QPushButton* m_prevBtn;
    QPushButton* m_nextBtn;
    QPushButton* m_checkBtn;
    QPushButton* m_backBtn;
    QPushButton* m_viewWordsBtn;
    QWidget* m_pageContainer;
    QVBoxLayout* m_pageLayout;
};

#endif // CLOZEPANEL_H
