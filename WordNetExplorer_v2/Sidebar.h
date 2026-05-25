#ifndef SIDEBAR_H
#define SIDEBAR_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>

enum class SidebarPage {
    Search,      // 查询
    Favorites,   // 收藏
    Statistics,  // 统计
    Recite,      // 背诵
    Practice,    // 练习（新增）
    Settings     // 设置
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
    SidebarPage m_currentPage = SidebarPage::Search;
    QMap<QPushButton*, SidebarPage> m_buttonMap;
};

#endif // SIDEBAR_H
