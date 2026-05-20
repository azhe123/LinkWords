#include "ai_part.h"
#include <QApplication>
#include <QList>
#include <QPointF>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1. 让我们的窗口华丽诞生 desuwa！
    AI_part w;

    // =========================================================================
    // 📊 强力测试：构建一组无比优美的“背词正确率波动曲线”数据喵！
    // =========================================================================
    QList<QPointF> testChartData;

    // QPointF(X轴坐标, Y轴坐标) -> 对应 (关卡数/天数, 正确率百分比) desuwa
    testChartData.append(QPointF(1, 95.0)); // 第 1 关：95% 喵
    testChartData.append(QPointF(2, 70.5)); // 第 2 关：遇到了困难，暴跌到 70.5% desuwa
    testChartData.append(QPointF(3, 85.0)); // 第 3 关：状态回升，85% 喵
    testChartData.append(QPointF(4, 62.0)); // 第 4 关：遭遇肉鸽大 Boss，跌到 62%
    testChartData.append(QPointF(5, 90.0)); // 第 5 关：复盘发力，猛冲到 90% desuwa
    testChartData.append(QPointF(6, 98.5)); // 第 6 关：几近完美，98.5% 喵
    testChartData.append(QPointF(7, 100.0));// 第 7 关：觉醒！100% 满分 desuwa！

    // 2. 核心大招：强行把数据喂给您的画图接口喵！
    w.drawAccuracyChart(testChartData);

    // 3. 最后让窗口呈现在屏幕最中央 desuwa！
    w.show();

    return a.exec();
}
