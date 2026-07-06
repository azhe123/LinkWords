#ifndef EDITDISTANCE_H
#define EDITDISTANCE_H
#include <QString>

class EditDistance
{
public:
    static int compute(const QString &a, const QString &b);
    static bool isConfusable(const QString &a, const QString &b);
};

#endif // EDITDISTANCE_H
