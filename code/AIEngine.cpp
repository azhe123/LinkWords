#include "AIEngine.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QDebug>

static QString settingsPath()
{
    QString dir = QCoreApplication::applicationDirPath() + "/data";
    QDir().mkpath(dir);
    return dir + "/settings.ini";
}

AIEngine& AIEngine::instance()
{
    static AIEngine inst;
    return inst;
}

AIEngine::AIEngine()
{
    m_networkManager = new QNetworkAccessManager(this);
}

// ============================================================
// API 密钥管理（Base64 加密存储）
// ============================================================
void AIEngine::saveApiKey(const QString &key)
{
    if (key.isEmpty()) return;
    QSettings settings(settingsPath(), QSettings::IniFormat);
    QByteArray encrypted = key.toUtf8().toBase64();
    settings.setValue("api_key", encrypted);
    qDebug() << "[AIEngine] API 密钥已安全存储";
}

QString AIEngine::loadApiKey()
{
    QSettings settings(settingsPath(), QSettings::IniFormat);
    QByteArray encrypted = settings.value("api_key").toByteArray();
    if (encrypted.isEmpty()) return QString();
    return QString::fromUtf8(QByteArray::fromBase64(encrypted));
}

bool AIEngine::hasApiKey() const
{
    QSettings settings(settingsPath(), QSettings::IniFormat);
    return !settings.value("api_key").toByteArray().isEmpty();
}

void AIEngine::clearApiKey()
{
    QSettings settings(settingsPath(), QSettings::IniFormat);
    settings.remove("api_key");
    settings.sync();
    qDebug() << "[AIEngine] API 密钥已清除";
}

// ============================================================
// 生成例句 + 填空练习
// ============================================================
void AIEngine::generateExampleSentence(const QString &word)
{
    m_pendingWord = word;

    QString apiKey = loadApiKey();
    if (apiKey.isEmpty()) {
        emit aiRequestFailed("请先在设置中输入 API Key");
        return;
    }

    QString prompt = QString(
        "请为英语单词【%1】生成一个生活化的英文例句，并附带中文翻译。"
        "请严格按照以下 JSON 格式返回，不要包含任何其他解释文字或 Markdown 标记：\n"
        "{\n"
        "  \"example\": \"完整的英文例句\",\n"
        "  \"translation\": \"例句的中文翻译\"\n"
        "}"
    ).arg(word);

    sendRequest(prompt);
}

void AIEngine::generateBatchSentences(const QStringList &words)
{
    m_batchMode = true;
    m_pendingBatch = words;

    QString apiKey = loadApiKey();
    if (apiKey.isEmpty()) {
        emit aiRequestFailed("请先在设置中输入 API Key");
        return;
    }

    // 用换行列出一个句子一个
    QString wordList;
    for (const QString& w : words)
        wordList += "  " + w + "\n";

    QString prompt = QString(
        "请为以下英语单词各生成一个生活化的英文例句，并附带中文翻译。\n"
        "请严格按照以下 JSON 格式返回，不要包含任何其他文字或 Markdown 标记：\n"
        "{\n"
        "  \"sentences\": [\n"
        "    {\"word\": \"单词1\", \"example\": \"英文例句1\", \"translation\": \"中文翻译1\"},\n"
        "    {\"word\": \"单词2\", \"example\": \"英文例句2\", \"translation\": \"中文翻译2\"}\n"
        "  ]\n"
        "}\n"
        "单词列表：\n%1"
    ).arg(wordList);

    sendRequest(prompt);
}

// ============================================================
// 发送网络请求
// ============================================================
void AIEngine::sendRequest(const QString &prompt)
{
    QString apiKey = loadApiKey();
    if (apiKey.isEmpty()) {
        emit aiRequestFailed("API Key 未设置");
        return;
    }

    QUrl url("https://api.deepseek.com/v1/chat/completions");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", QString("Bearer %1").arg(apiKey).toUtf8());

    QJsonObject rootObj;
    rootObj["model"] = "deepseek-chat";

    QJsonArray messagesArray;
    QJsonObject messageObj;
    messageObj["role"] = "user";
    messageObj["content"] = prompt;
    messagesArray.append(messageObj);
    rootObj["messages"] = messagesArray;

    QJsonObject responseFormat;
    responseFormat["type"] = "json_object";
    rootObj["response_format"] = responseFormat;

    QJsonDocument doc(rootObj);
    QByteArray postData = doc.toJson();

    QNetworkReply *reply = m_networkManager->post(request, postData);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        onReplyFinished(reply);
    });
}

// ============================================================
// 处理 AI 返回结果
// ============================================================
void AIEngine::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit aiRequestFailed(QString("网络请求失败: %1").arg(reply->errorString()));
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument responseDoc = QJsonDocument::fromJson(responseData);

    if (responseDoc.isNull() || !responseDoc.isObject()) {
        emit aiRequestFailed("服务器返回的不是合法的 JSON 报文");
        return;
    }

    QJsonObject jsonObj = responseDoc.object();
    if (!jsonObj.contains("choices")) {
        emit aiRequestFailed("API 返回格式异常");
        return;
    }

    QJsonArray choices = jsonObj["choices"].toArray();
    QJsonObject firstChoice = choices[0].toObject();
    QJsonObject message = firstChoice["message"].toObject();
    QString aiContent = message["content"].toString().trimmed();

    // 清理可能的 Markdown 标记
    if (aiContent.startsWith("```json"))
        aiContent = aiContent.remove("```json").remove("```").trimmed();
    else if (aiContent.startsWith("```"))
        aiContent = aiContent.remove("```").trimmed();

    QJsonDocument innerDoc = QJsonDocument::fromJson(aiContent.toUtf8());

    if (m_batchMode && innerDoc.isObject()) {
        QJsonObject resultObj = innerDoc.object();
        QJsonArray sentences = resultObj["sentences"].toArray();
        for (const QJsonValue &val : sentences) {
            QJsonObject s = val.toObject();
            QString word = s["word"].toString();
            QString example = s["example"].toString();
            QString translation = s["translation"].toString();
            if (!word.isEmpty())
                emit exampleReady(word, example, translation, QString(), QString());
        }
    } else if (!innerDoc.isNull() && innerDoc.isObject()) {
        QJsonObject resultObj = innerDoc.object();
        QString example = resultObj["example"].toString();
        QString translation = resultObj["translation"].toString();
        emit exampleReady(m_pendingWord, example, translation, QString(), QString());
    } else {
        emit aiRequestFailed("AI 返回内容解析失败");
    }

    m_batchMode = false;
    m_pendingBatch.clear();
}
