#ifndef THEME_H
#define THEME_H

#include <QString>
#include <QColor>

struct ThemeColors {
    // 背景
    QString pageBg;
    QString cardBg;
    QString cardAltBg;
    QString sidebarBg;
    QString sidebarHover;
    QString sidebarChecked;
    QString inputBg;
    QString graphBg;
    // 边框
    QString border;
    QString borderSidebar;
    QString borderSubtle;
    // 文本
    QString textPrimary;
    QString textSecondary;
    QString textMuted;
};

class Theme {
public:
    static ThemeColors colors();
};

#endif // THEME_H
