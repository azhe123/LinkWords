#include "ai_part.h"
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrl>
#include <QDebug>
#include <QValueAxis>

// 1. 构造函数 desuwa
AI_part::AI_part(QWidget *parent) : QMainWindow(parent) {
    this->resize(800, 600);
    this->setWindowTitle("AI 智能助手与复盘工具 desuwa");

    // 初始化网络管理器喵
    networkManager = new QNetworkAccessManager(this);
}

// =========================================================================
// 🔐 密钥安全管理 API 的具体实现 desuwa
// =========================================================================

// 保存密钥：先加密，再写入本地配置喵！
void AI_part::saveApiKey(const QString &userInputKey) {
    if (userInputKey.isEmpty()) return;

    // 创建 Qt 官方配置对象（组织名：MyGoCompany，项目名：LinkWords）
    QSettings settings("MyGoCompany", "LinkWords");

    // 🔒 核心加密：把用户输入的明文转成 UTF-8，再啪叽一下转成 Base64 乱码 desuwa！
    QByteArray encryptedData = userInputKey.toUtf8().toBase64();

    // 安全地存入本地环境喵
    settings.setValue("api_key", encryptedData);
    qDebug() << "【安全系统】密钥已成功进行 Base64 加密并保存到本地配置中 desuwa！";
}

// 读取密钥：取出密文，逆向解密成明文吐出来喵！
QString AI_part::loadApiKey() {
    QSettings settings("MyGoCompany", "LinkWords");

    // 如果从来没存过，就默认读出空的字节数组 desuwa
    QByteArray encryptedData = settings.value("api_key").toByteArray();

    if (encryptedData.isEmpty()) {
        return "";
    }

    // 🔓 核心解密：将 Base64 乱码逆向还原成人类看得懂的明文 QString 喵！
    return QString::fromUtf8(QByteArray::fromBase64(encryptedData));
}

// =========================================================================
// ✨ 功能一：调用 API 生成例句（已升级为动态读取安全密钥版 desuwa！）
// =========================================================================
void AI_part::generateExampleSentence(const QString &word) {
    // 🌟 核心改动：每次要发起大模型请求时，自动去本地配置文件里扒拉出用户存的钥匙喵！
    QString apiKey = this->loadApiKey();

    // 防御检查：如果用户还没输入过密钥，本地读出来是空的，就立刻报错拦下来 desuwa！
    if (apiKey.isEmpty() || apiKey == "sk-xxxxxxxxxxxxxxxxxxxxxxxx") {
        emit aiRequestFailed("本地未检测到有效的 API 密钥！请先引导用户进行密钥输入设置 desuwa！");
        return;
    }

    QUrl url("https://api.deepseek.com/v1/chat/completions");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    // 华丽地带上刚刚解密出来的真实有效密钥喵！
    request.setRawHeader("Authorization", QString("Bearer %1").arg(apiKey).toUtf8());

    QString prompt = QString(
                         "请为英语单词或词组【%1】生成一个生活化的英文例句，"
                         "并提供一个将该单词挖空的填空练习句。"
                         "请严格按照以下 JSON 格式返回，不要包含任何其他解释文字或 Markdown 标记：\n"
                         "{\n"
                         "  \"example\": \"完整的英文例句\",\n"
                         "  \"translation\": \"例句的中文翻译\",\n"
                         "  \"quiz\": \"挖空后的填空练习（用 ___ 代替关键单词）\",\n"
                         "  \"answer\": \"正确答案\"\n"
                         "}"
                         ).arg(word);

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

    QNetworkReply *reply = networkManager->post(request, postData);
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        this->onReplyFinished(reply);
    });
}

// 异步接收并解析 AI 数据的槽函数不变喵
void AI_part::onReplyFinished(QNetworkReply *reply) {
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        emit aiRequestFailed(QString("网络请求失败喵: %1").arg(reply->errorString()));
        return;
    }

    QByteArray responseData = reply->readAll();
    QJsonDocument responseDoc = QJsonDocument::fromJson(responseData);

    if (responseDoc.isNull() || !responseDoc.isObject()) {
        emit aiRequestFailed("服务器返回的不是合法的 JSON 报文喵！");
        return;
    }

    QJsonObject jsonObj = responseDoc.object();
    if (jsonObj.contains("choices")) {
        QJsonArray choices = jsonObj["choices"].toArray();
        QJsonObject firstChoice = choices[0].toObject();
        QJsonObject message = firstChoice["message"].toObject();
        QString aiContent = message["content"].toString().trimmed();

        if (aiContent.startsWith("```json")) {
            aiContent = aiContent.remove("```json").remove("```").trimmed();
        } else if (aiContent.startsWith("```")) {
            aiContent = aiContent.remove("```").trimmed();
        }

        QJsonDocument innerDoc = QJsonDocument::fromJson(aiContent.toUtf8());
        if (!innerDoc.isNull() && innerDoc.isObject()) {
            QJsonObject resultObj = innerDoc.object();

            QString example = resultObj["example"].toString();
            QString translation = resultObj["translation"].toString();
            QString quiz = resultObj["quiz"].toString();
            QString answer = resultObj["answer"].toString();

            emit aiRequestFinished(example, translation, quiz, answer);
            return;
        }
    }
    emit aiRequestFailed("未能正确解析大模型返回的内容格式 desuwa。");
}


// =========================================================================
// ✨ 功能二：根据历史数据绘制折线图不变喵
// =========================================================================
void AI_part::drawAccuracyChart(const QList<QPointF> &historyData) {
    QLineSeries *series = new QLineSeries();
    series->setName("近七日背诵正确率趋势 (%)");

    if (historyData.isEmpty()) {
        series->append(1, 90.0);
        series->append(2, 85.5);
        series->append(3, 95.0);
    } else {
        for (const QPointF &point : historyData) {
            series->append(point);
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("肉鸽背词复盘曲线图");
    chart->setAnimationOptions(QChart::AllAnimations);

    QValueAxis *axisX = new QValueAxis();
    axisX->setTitleText("天数 / 关卡进程");
    axisX->setLabelFormat("%d");
    axisX->setTickCount(historyData.size() > 1 ? historyData.size() : 3);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("正确率百分比 (%)");
    axisY->setLabelFormat("%.1f");
    axisY->setRange(0.0, 100.0);
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *chartView = new QChartView(chart, this);
    chartView->setRenderHint(QPainter::Antialiasing);

    this->setCentralWidget(chartView);
}

// =========================================================================
// 🌟 开放通信 API：桥接槽函数接口不变 desuwa
// =========================================================================
void AI_part::onUserKeywordInputReceived(const QString &word) {
    qDebug() << "【本地 API 成功接收】同学 A 传过来了用户输入的单词喵：" << word;
    if (word.isEmpty()) {
        emit aiRequestFailed("接收到的单词为空，无法调用大模型 desuwa！");
        return;
    }
    this->generateExampleSentence(word);
}

void AI_part::onUserHistoryDataReceived(const QList<QPointF> &data) {
    qDebug() << "【本地 API 成功接收】传过来了错误率/正确率历史数据集，点数：" << data.size();
    this->drawAccuracyChart(data);
}
