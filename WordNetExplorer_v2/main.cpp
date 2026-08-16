#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("WordNet Explorer");
    app.setStyle("Fusion");

    // 全局字体
    QFont font("Microsoft YaHei", 10);
    app.setFont(font);

    MainWindow window;
    window.show();

    return app.exec();
}
