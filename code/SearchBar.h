#ifndef SEARCHBAR_H
#define SEARCHBAR_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>

class SearchBar : public QWidget
{
    Q_OBJECT

public:
    explicit SearchBar(QWidget* parent = nullptr);
    void setText(const QString& text);
    void clear();

signals:
    void searchRequested(const QString& word);

private slots:
    void onSearchClicked();

private:
    QLineEdit* m_input;
    QPushButton* m_searchBtn;
};

#endif
