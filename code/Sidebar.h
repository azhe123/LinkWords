#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QMap>

enum class SidebarPage {
    Home,
    Search,
    Favorites,
    Settings
};

class Sidebar : public QWidget
{
    Q_OBJECT

public:
    explicit Sidebar(QWidget* parent = nullptr);
    void setActivePage(SidebarPage page);

signals:
    void pageChanged(SidebarPage page);

private:
    void createButton(const QString& icon, const QString& text, SidebarPage page);
    void onButtonClicked();

    QVBoxLayout* m_layout;
    SidebarPage m_currentPage = SidebarPage::Home;
    QMap<QPushButton*, SidebarPage> m_buttonMap;
};

#endif
