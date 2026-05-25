#include "FavoritesPanel.h"
#include <QVBoxLayout>
#include <QLabel>

FavoritesPanel::FavoritesPanel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet("background: #0f1535; border-radius: 16px; border: 1px dashed #ffd700; margin: 20px;");

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setAlignment(Qt::AlignCenter);

    QLabel* icon = new QLabel("⭐", this);
    icon->setStyleSheet("font-size: 48px; background: transparent; border: none;");
    icon->setAlignment(Qt::AlignCenter);
    layout->addWidget(icon);

    QLabel* title = new QLabel("收藏夹", this);
    title->setStyleSheet("font-size: 20px; font-weight: bold; color: #ffd700; background: transparent; border: none;");
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    QLabel* hint = new QLabel("预留接口:\naddToFavorites()\nremoveFromFavorites()\ngetFavorites()\nexportToAnki()", this);
    hint->setStyleSheet("font-size: 12px; color: #4a5568; background: transparent; border: none;");
    hint->setAlignment(Qt::AlignCenter);
    layout->addWidget(hint);

    m_listWidget = new QListWidget(this);
    m_listWidget->setStyleSheet("background: #0a0e27; color: white; border: 1px solid #1a237e; border-radius: 8px;");
    m_listWidget->setMaximumWidth(400);
    layout->addWidget(m_listWidget, 0, Qt::AlignHCenter);
}

void FavoritesPanel::addToFavorites(const WordEntry& entry)
{
    // TODO: 后端实现
    Q_UNUSED(entry)
}

void FavoritesPanel::removeFromFavorites(const QString& word)
{
    // TODO: 后端实现
    Q_UNUSED(word)
}

QVector<WordEntry> FavoritesPanel::getFavorites()
{
    // TODO: 后端实现
    return QVector<WordEntry>();
}

bool FavoritesPanel::isFavorite(const QString& word)
{
    // TODO: 后端实现
    Q_UNUSED(word)
    return false;
}

void FavoritesPanel::exportToAnki()
{
    // TODO: 后端实现
}
