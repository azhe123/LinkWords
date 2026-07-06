#ifndef LOADINGWIDGET_H
#define LOADINGWIDGET_H

#include <QWidget>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QPropertyAnimation>

class LoadingWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LoadingWidget(QWidget* parent = nullptr);
    void setProgress(int current, int total);
    void setFinished();
    void setStatusText(const QString& text);

private:
    QLabel* m_titleLabel;
    QLabel* m_subtitleLabel;
    QProgressBar* m_progressBar;
    QLabel* m_statusLabel;
};

#endif // LOADINGWIDGET_H
