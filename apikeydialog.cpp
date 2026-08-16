#include "apikeydialog.h"
#include "ui_apikeydialog.h"
#include <QMessageBox>

ApiKeyDialog::ApiKeyDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ApiKeyDialog)
{
    ui->setupUi(this);
}

ApiKeyDialog::~ApiKeyDialog()
{
    delete ui;
}

void ApiKeyDialog::on_btn_ok_clicked() {
    // 1. 获取输入框里的文本，trimmed() 可以自动去掉用户不小心多打的前后空格
    QString apiKey = ui->le_api_key->text().trimmed();

    // 2. 如果用户啥也没输，弹出一个警告框阻止他提交
    if (apiKey.isEmpty()) {
        QMessageBox::warning(this, "提示", "API Key 不能为空喵！");
        return;
    }

    // 3. 【核心对接点】把这个 Key 传给负责第三部分（AI集成）同学的接口
    // 查阅他写在 README 里的类或函数名。
    // 假设他留下的接口叫 AI_Part::setApiKey(QString)，那么你直接在这里调用：
    // AI_Part::setApiKey(apiKey);

    // 4. 大功告成，通知窗口关闭，并返回“接受”状态（QDialog::Accepted）
    this->accept();
}
