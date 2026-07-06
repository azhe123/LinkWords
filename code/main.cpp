#include <QApplication>
#include <QFont>
#include <QStyleFactory>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("LinkWords");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("LinkWords");

    // 全局 Fusion 风格
    app.setStyle(QStyleFactory::create("Fusion"));

    // 全局字体
    QFont font = app.font();
    font.setFamily("Microsoft YaHei");
    font.setPointSize(10);
    app.setFont(font);

    // 全局样式微调
    app.setStyleSheet(R"(
        QToolTip {
            background: #1e293b;
            color: #e2e8f0;
            border: 1px solid #334155;
            padding: 4px 8px;
            border-radius: 4px;
        }
        QScrollBar:vertical {
            background: #0f172a;
            width: 8px;
            margin: 0;
        }
        QScrollBar::handle:vertical {
            background: #334155;
            border-radius: 4px;
            min-height: 30px;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {
            height: 0;
        }
    )");

    MainWindow window;
    window.show();

    return app.exec();
}
