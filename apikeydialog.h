#ifndef APIKEYDIALOG_H
#define APIKEYDIALOG_H

#include <QDialog>

namespace Ui {
class ApiKeyDialog;
}

class ApiKeyDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ApiKeyDialog(QWidget *parent = nullptr);
    ~ApiKeyDialog();

private slots:
    void on_btn_ok_clicked(); // 告诉程序，我们为按钮点击准备了一个函数

private:
    Ui::ApiKeyDialog *ui;
};

// apikeydialog.h 内部

#endif // APIKEYDIALOG_H
