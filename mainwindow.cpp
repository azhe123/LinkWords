#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "apikeydialog.h"
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ==========================================
    // 1. 左边列表导航栏翻页
    // ==========================================
    connect(ui->listWidget, &QListWidget::currentRowChanged, this, [=](int currentRow) {
        if (currentRow >= 0 && currentRow < ui->stackedWidget->count()) {
            ui->stackedWidget->setCurrentIndex(currentRow);
        }
    });

    // ==========================================
    // 2. 初始化图形画布变量（第一页：单词星系）
    // ==========================================
    scene = nullptr;
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);
    drawNetwork("sparkle"); // 启动时默认绘制

    // ==========================================
    // 3. API Key 弹窗
    // ==========================================
    connect(ui->btn_api_config, &QPushButton::clicked, this, [=]{
        ApiKeyDialog dialog(this);
        dialog.exec();
    });

    // ==========================================
    // 4. 第二页：卡组背诵界面的交互事件绑定
    // ==========================================
    initReviewData();

    connect(ui->btn_flip_card, &QPushButton::clicked, this, [=](){
        m_isFlipped = !m_isFlipped;
        updateCardDisplay();
    });

    connect(ui->btn_know, &QPushButton::clicked, this, [=](){
        if (!m_reviewList.isEmpty()) {
            m_currentReviewIndex = (m_currentReviewIndex + 1) % m_reviewList.size();
            m_isFlipped = false;
            updateCardDisplay();
        }
    });

    connect(ui->btn_unknown, &QPushButton::clicked, this, [=](){
        if (!m_reviewList.isEmpty()) {
            m_currentReviewIndex = (m_currentReviewIndex + 1) % m_reviewList.size();
            m_isFlipped = false;
            updateCardDisplay();
        }
    });

    // ==========================================
    // 5. 💡 第三页：AI 场景辨析前端联动（直接用代码隐身！）
    // ==========================================
    // 🛠️ 绝杀：在这里直接用代码让解析标签隐身！不需要在 UI 界面里找 visible 了
    ui->lbl_ai_analysis->setVisible(false);

    initAiQuiz(); // 加载预设的 AI 题目

    // 绑定“检查答案”按钮
    connect(ui->btn_check_answer, &QPushButton::clicked, this, [=](){
        // 获取用户在输入框里手敲的文本，并去掉前后的空格
        QString userAnswer = ui->le_user_answer->text().trimmed();

        if (userAnswer.isEmpty()) {
            ui->lbl_ai_analysis->setText("⚠️ 你还没有输入答案哦！");
            ui->lbl_ai_analysis->setStyleSheet("color: #E67E22; font-weight: bold;");
            ui->lbl_ai_analysis->setVisible(true);
            return;
        }

        // 动态对比答案（忽略大小写）
        if (userAnswer.compare(m_correctAnswer, Qt::CaseInsensitive) == 0) {
            // 答对了！显示绿色鼓励，并放出同学 C 下周要接的 AI 场景解析
            QString successText = QString(
                                      "🎉 恭喜答对！正确答案就是【%1】\n\n"
                                      "🤖 【AI 场景深度辨析】：\n"
                                      "scintillate 和 coruscate 都有闪烁的意思。但 scintillate 更侧重于精神、智慧的‘才华横溢’或‘火花四溅’；"
                                      "而 coruscate 更多用于物理上钻石、光芒的‘金碧辉煌’。此处形容才智（wit），用 scintillate 堪称完美！"
                                      ).arg(m_correctAnswer);

            ui->lbl_ai_analysis->setText(successText);
            ui->lbl_ai_analysis->setStyleSheet("color: #27AE60; font-size: 13px;"); // 绿色
        } else {
            // 答错了，显示红色提示
            ui->lbl_ai_analysis->setText("❌ 答案好像不对哦，再仔细想想？可以去第一页图谱里找找灵感！");
            ui->lbl_ai_analysis->setStyleSheet("color: #C0392B; font-weight: bold;"); // 红色
        }

        // 无论对错，点击检查后让这个原本隐藏的标签啪地一下显形！
        ui->lbl_ai_analysis->setVisible(true);
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ===================================================
// 💡 初始化第三页的 AI 填空题目
// ===================================================
void MainWindow::initAiQuiz() {
    // 模拟同学 C 下周调用 AI 场景辨析生成的带空缺句子
    QString aiSentence = "【AI 场景填空挑战】\n\nHer wit _______________ throughout the evening, captivating everyone.";
    ui->lbl_ai_sentence->setText(aiSentence);
    ui->lbl_ai_sentence->setStyleSheet("font-size: 14px; color: #2C3E50;");

    // 设定正确答案
    m_correctAnswer = "scintillate";
}

// ===================================================
// 卡组背诵数据加载与更新（保持不变）
// ===================================================
void MainWindow::initReviewData() {
    m_reviewList.append({"scintillate", "v. 发出闪烁的光芒，闪耀", "/ˈsɪntɪleɪt/", {}, {}, {}, "Her wit scintillated throughout the evening."});
    m_reviewList.append({"coruscate", "v. 闪烁，闪光，焕发光彩", "/ˈkɒrəskeɪt/", {}, {}, {}, "The diamonds coruscated in the candlelight."});
    m_reviewList.append({"reflect", "v. 反射，沉思，反映", "/rɪˈflekt/", {}, {}, {}, "The water reflects the sunlight nicely."});
    m_currentReviewIndex = 0;
    m_isFlipped = false;
    updateCardDisplay();
}

void MainWindow::updateCardDisplay() {
    if (m_reviewList.isEmpty() || m_currentReviewIndex >= m_reviewList.size()) return;
    WordEntry currentEntry = m_reviewList[m_currentReviewIndex];
    ui->lbl_back_word->setText(currentEntry.word);
    ui->lbl_back_phonetic->setText(currentEntry.phonetic);

    if (m_isFlipped) {
        QString details = QString("【释义】 %1\n\n【例句】 %2").arg(currentEntry.meaning).arg(currentEntry.example);
        ui->lbl_back_meaning->setText(details);
        ui->lbl_back_meaning->setVisible(true);
    } else {
        ui->lbl_back_meaning->setVisible(false);
    }
}

// ===================================================
// 💡 第一页网络重绘系统：金蝉脱壳（保持不变）
// ===================================================
void MainWindow::drawNetwork(QString centerWord) {
    QGraphicsScene* newScene = new QGraphicsScene(this);
    struct RelatedWord {
        QString word;
        double relation;
    };
    QVector<RelatedWord> relatedList;

    if (centerWord == "sparkle") {
        relatedList.append({"scintillate", 0.9});
        relatedList.append({"coruscate",   0.75});
        relatedList.append({"shine",       0.5});
        relatedList.append({"reflect",     0.3});
    } else {
        relatedList.append({centerWord + "的衍生A", 0.85});
        relatedList.append({centerWord + "的衍生B", 0.65});
        relatedList.append({centerWord + "的衍生C", 0.45});
    }

    int N = relatedList.size();
    for (int i = 0; i < N; ++i) {
        double angle = i * (2 * M_PI / N) + (M_PI / 4.0);
        double R = (1.0 - relatedList[i].relation) * 150 + 75;
        double x = R * std::cos(angle);
        double y = R * std::sin(angle);

        int lineWidth = 1;
        if (relatedList[i].relation > 0.7) {
            lineWidth = 2;
        } else {
            lineWidth = 1;
        }
        int alpha = relatedList[i].relation * 200 + 55;
        QPen linePen(QColor(120, 144, 156, alpha), lineWidth, Qt::DashLine);

        newScene->addLine(0, 0, x, y, linePen);

        WordBubble* bubble = new WordBubble(x, y, 90, 35);
        bubble->setPen(QPen(QColor(133, 193, 233), 1));
        bubble->setBrush(QBrush(QColor(250, 252, 254)));
        bubble->setData(0, relatedList[i].word);

        connect(bubble, &WordBubble::bubbleClicked, this, &MainWindow::drawNetwork);
        newScene->addItem(bubble);

        QGraphicsTextItem* wordText = newScene->addText(relatedList[i].word);
        wordText->setDefaultTextColor(QColor(84, 110, 122));
        wordText->setAcceptedMouseButtons(Qt::NoButton);

        QRectF textRect = wordText->boundingRect();
        wordText->setPos(x - textRect.width() / 2, y - textRect.height() / 2);
    }

    QPen centerPen(QColor(41, 128, 185), 2);
    QBrush centerBrush(QColor(235, 245, 251));
    newScene->addEllipse(-55, -25, 110, 50, centerPen, centerBrush);

    QGraphicsTextItem* centerText = newScene->addText(centerWord);
    centerText->setDefaultTextColor(QColor(41, 128, 185));
    QRectF centerTextRect = centerText->boundingRect();
    centerText->setPos(-centerTextRect.width() / 2, -centerTextRect.height() / 2);

    QGraphicsScene* oldScene = scene;
    scene = newScene;
    ui->graphicsView->setScene(scene);
    ui->graphicsView->setAlignment(Qt::AlignCenter);

    if (oldScene != nullptr) {
        oldScene->deleteLater();
    }
}