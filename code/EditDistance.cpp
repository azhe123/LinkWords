#include "EditDistance.h"
#include <QVector>
#include <algorithm>

int EditDistance::compute(const QString &a, const QString &b)
{
    int m = a.length();
    int n = b.length();
    QVector<QVector<int>> dp(m + 1, QVector<int>(n + 1, 0));
    for (int i = 0; i <= m; ++i) dp[i][0] = i;
    for (int j = 0; j <= n; ++j) dp[0][j] = j;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (a[i - 1] == b[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1];
            } else {
                dp[i][j] = 1 + std::min({dp[i - 1][j], dp[i][j - 1], dp[i - 1][j - 1]});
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
