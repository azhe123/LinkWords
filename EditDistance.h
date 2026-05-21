#ifndef EDITDISTANCE_H
#define EDITDISTANCE_H
#include <QString>

class EditDistance
{
public:
    static int compute(const QString &a, const QString &b);  //计算编辑距离
    static bool isConfusable(const QString &a, const QString &b);  //判断是否是形近词（编辑距离<=2）
};

#endif // EDITDISTANCE_H
