#ifndef AIENGINE_H
#define AIENGINE_H

#include <QObject>
#include <QString>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QList>
#include <QPointF>
#include <QSettings>

class AIEngine : public QObject
{
    Q_OBJECT

public:
    static AIEngine& instance();

    // ========== 密钥管理 ==========
    void saveApiKey(const QString &key);
    QString loadApiKey();
    bool hasApiKey() const;
    void clearApiKey();

    // ========== AI 例句生成 ==========
    void generateExampleSentence(const QString &word);
    void generateBatchSentences(const QStringList &words);

signals:
    // AI 请求成功 - 例句模式
    void exampleReady(const QString &word, const QString &example,
                      const QString &translation, const QString &quiz, const QString &answer);

    // AI 请求失败
    void aiRequestFailed(const QString &errorString);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    AIEngine();
    ~AIEngine() = default;
    AIEngine(const AIEngine&) = delete;
    AIEngine& operator=(const AIEngine&) = delete;

    void sendRequest(const QString &prompt);

    QNetworkAccessManager *m_networkManager;
    QString m_pendingWord;
    QStringList m_pendingBatch;
    bool m_batchMode = false;
};

#endif
