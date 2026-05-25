#include "Sidebar.h"
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>

Sidebar::Sidebar(QWidget* parent) : QWidget(parent)
{
    setFixedWidth(70);
    setStyleSheet(R"(
        Sidebar {
            background: #0f1535;
            border-right: 1px solid #1a237e;
        }
    )");

    m_layout = new QVBoxLayout(this);
    m_layout->setSpacing(8);
    m_layout->setContentsMargins(8, 20, 8, 20);
    m_layout->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

    QLabel* logo = new QLabel("W", this);
    logo->setStyleSheet("font-size: 24px; font-weight: bold; color: #00d4ff;");
    logo->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(logo);

    QLabel* logoText = new QLabel("WordNet", this);
    logoText->setStyleSheet("font-size: 9px; color: #4a5568; margin-bottom: 10px;");
    logoText->setAlignment(Qt::AlignCenter);
    m_layout->addWidget(logoText);

    QFrame* line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background: #1a237e; max-height: 1px; margin: 5px 0;");
    m_layout->addWidget(line);

    createButton("Q", "查询", SidebarPage::Search);
    createButton("F", "收藏", SidebarPage::Favorites);
    createButton("S", "统计", SidebarPage::Statistics);
    createButton("R", "背诵", SidebarPage::Recite);
    createButton("P", "练习", SidebarPage::Practice);  // 新增

    m_layout->addStretch();

    createButton("G", "设置", SidebarPage::Settings);
}

void Sidebar::createButton(const QString& icon, const QString& text, SidebarPage page)
{
    QPushButton* btn = new QPushButton(this);
    btn->setFixedSize(54, 54);
    btn->setCheckable(true);
    btn->setText(icon + "\n" + text);
    btn->setStyleSheet(R"(
        QPushButton {
            border: none;
            border-radius: 12px;
            background: transparent;
            color: #4a5568;
            font-size: 10px;
            padding: 4px;
        }
        QPushButton:hover {
            background: #1a237e;
            color: #64748b;
        }
        QPushButton:checked {
            background: #1a237e;
            color: #00d4ff;
            border: 2px solid #00d4ff;
        }
    )");

    m_buttonMap[btn] = page;
    connect(btn, &QPushButton::clicked, this, &Sidebar::onButtonClicked);
    m_layout->addWidget(btn);

    if (page == m_currentPage) {
        btn->setChecked(true);
    }
}

void Sidebar::setActivePage(SidebarPage page)
{
    m_currentPage = page;
    for (auto it = m_buttonMap.begin(); it != m_buttonMap.end(); ++it) {
        it.key()->setChecked(it.value() == page);
    }
}

void Sidebar::onButtonClicked()
{
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (btn && m_buttonMap.contains(btn)) {
        SidebarPage page = m_buttonMap[btn];
        setActivePage(page);
        emit pageChanged(page);
    }
}
