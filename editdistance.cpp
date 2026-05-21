#include "EditDistance.h"
#include <QVector>
#include <algorithm>

int EditDistance::compute(const QString &a, const QString &b)
{
    int m = a.length();
    int n = b.length();

    QVector<QVector<int>> dp(m + 1, QVector<int>(n + 1, 0));  //创建dp表，记录a的前i个字母和b的前j个字母的编辑距离

    for (int i = 0; i <= m; ++i) dp[i][0] = i;  //删除i个字母
    for (int j = 0; j <= n; ++j) dp[0][j] = j;  //添加j个字母

    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (a[i - 1] == b[j - 1]) {   //当前位置字母相等
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + std::min({dp[i - 1][j],     // 删除
                                         dp[i][j - 1],     // 插入
                                         dp[i - 1][j - 1]}); // 替换
            }
        }
    }

    return dp[m][n];
}

bool EditDistance::isConfusable(const QString &a, const QString &b)
{
    if (a == b) return false;
    return compute(a, b) <= 2;
}