#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>
#include <QStack>

class Dialog : public QDialog {
    Q_OBJECT

public:
    Dialog(QWidget *parent = nullptr);

private slots:
    void onButtonClicked();   // 處理一般按鈕
    void onEqualClicked();    // 等號
    void onClearClicked();    // 清除
    void onBackspaceClicked();// 倒退刪除

private:
    QLineEdit *display;
    QString currentExpr;

    double evaluateExpression(const QString &expr);
};

#endif // DIALOG_H
