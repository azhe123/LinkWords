#ifndef AI_PART_H
#define AI_PART_H

#include <QMainWindow>
#include <QString>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QList>
#include <QPointF>

// 引入图表和配置管理所需的头文件喵
#include <QChartView>
#include <QChart>
#include <QLineSeries>
#include <QSettings>

class AI_part : public QMainWindow
{
    Q_OBJECT

public:
    explicit AI_part(QWidget *parent = nullptr);
    ~AI_part() = default;

    // 核心功能接口 desuwa
    void generateExampleSentence(const QString &word);
    void drawAccuracyChart(const QList<QPointF> &historyData);

    // =========================================================================
    // 🔐 密钥管理 API：对外开放的密钥存取接口喵！
    // =========================================================================
    // 供外部（比如同学 A）调用，把用户在界面输入的密钥存入系统注册表/配置文件
    void saveApiKey(const QString &userInputKey);

    // 供本地或外部调用，自动读取已经安全加密保存的密钥 desuwa
    QString loadApiKey();

public slots:
    // 同学 A 跨文件通信的对接槽函数
    void onUserKeywordInputReceived(const QString &word);
    void onUserHistoryDataReceived(const QList<QPointF> &data);

signals:
    void aiRequestFinished(const QString &example, const QString &translation, const QString &quiz, const QString &answer);
    void aiRequestFailed(const QString &errorString);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *networkManager;
};

#endif // AI_PART_H
