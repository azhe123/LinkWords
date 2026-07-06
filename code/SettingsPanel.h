#ifndef SETTINGSPANEL_H
#define SETTINGSPANEL_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QFrame>

class SettingsPanel : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsPanel(QWidget* parent = nullptr);
    void setApiKey(const QString& key);
    QString getApiKey() const;

signals:
    void apiKeySet(const QString& key);

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private slots:
    void onConfirmClicked();
    void onClearApi();
    void toggleApiSection();
    void toggleInfoSection();

private:
    QLineEdit* m_apiKeyInput;
    QPushButton* m_confirmBtn;
    QPushButton* m_clearBtn;
    QLabel* m_statusLabel;
    QFrame* m_apiHeader;
    QLabel* m_apiArrow;
    QWidget* m_apiContent;
    QFrame* m_infoHeader;
    QLabel* m_infoArrow;
    QWidget* m_infoContent;
    QString m_apiKey;
};

#endif
