#include "dialog.h"
#include <QGridLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QtMath>
#include <QDebug>

Dialog::Dialog(QWidget *parent) : QDialog(parent) {
    display = new QLineEdit(this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setFixedHeight(40);

    QStringList buttons = {
        "7", "8", "9", "/", "sin",
        "4", "5", "6", "*", "cos",
        "1", "2", "3", "-", "√",
        "0", ".", "C", "+", "←",
        "="
    };

    QGridLayout *grid = new QGridLayout;
    int pos = 0;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5 && pos < buttons.size() - 1; ++j) {
            QPushButton *btn = new QPushButton(buttons[pos], this);
            btn->setFixedSize(60, 40);
            grid->addWidget(btn, i, j);
            connect(btn, &QPushButton::clicked, this, &Dialog::onButtonClicked);
            pos++;
        }
    }

    QPushButton *eqBtn = new QPushButton("=", this);
    eqBtn->setFixedSize(310, 40);
    connect(eqBtn, &QPushButton::clicked, this, &Dialog::onEqualClicked);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(display);
    mainLayout->addLayout(grid);
    mainLayout->addWidget(eqBtn);
    setLayout(mainLayout);
    resize(340, 350);
}

void Dialog::onButtonClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    QString text = btn->text();

    if (text == "C") {
        onClearClicked();
        return;
    }
    if (text == "←") {
        onBackspaceClicked();
        return;
    }

    if (text == "√") {
        currentExpr += "√";
    } else {
        currentExpr += text;
    }

    display->setText(currentExpr);
}

void Dialog::onEqualClicked() {
    double result = evaluateExpression(currentExpr);
    display->setText(QString::number(result));
    currentExpr = QString::number(result);
}

void Dialog::onClearClicked() {
    currentExpr.clear();
    display->clear();
}

void Dialog::onBackspaceClicked() {
    if (!currentExpr.isEmpty()) {
        currentExpr.chop(1);
        display->setText(currentExpr);
    }
}

// --- 運算核心 ---
double Dialog::evaluateExpression(const QString &expr) {
    QString s = expr;
    s.replace("×", "*");
    s.replace("÷", "/");
    s.replace("√", "sqrt");

    // 先處理 sin/cos/sqrt
    // 僅支援簡單格式 sin(30) 等
    s.replace("sin", "s");
    s.replace("cos", "c");
    s.replace("sqrt", "r");

    // 用簡單堆疊法運算四則運算
    // 不支援括號（可擴充）
    QList<double> nums;
    QList<QChar> ops;
    QString num;

    auto applyOp = [](double a, double b, QChar op) -> double {
        switch (op.unicode()) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? a / b : 0;
        }
        return 0;
    };

    for (int i = 0; i < s.length(); ++i) {
        QChar ch = s[i];

        if (ch.isDigit() || ch == '.') {
            num += ch;
        } else if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
            if (!num.isEmpty()) {
                nums.append(num.toDouble());
                num.clear();
            }
            while (!ops.isEmpty() && ((ch == '+' || ch == '-') || (ch == '*' || ch == '/'))) {
                double b = nums.takeLast();
                double a = nums.takeLast();
                QChar op = ops.takeLast();
                nums.append(applyOp(a, b, op));
            }
            ops.append(ch);
        } else if (ch == 's' || ch == 'c' || ch == 'r') {
            // 取出後面的數字
            QString funcNum;
            i++;
            while (i < s.length() && (s[i].isDigit() || s[i] == '.')) {
                funcNum += s[i];
                i++;
            }
            i--; // 退一格回主迴圈
            double val = funcNum.toDouble();
            if (ch == 's') nums.append(qSin(val));
            else if (ch == 'c') nums.append(qCos(val));
            else if (ch == 'r') nums.append(qSqrt(val));
        }
    }

    if (!num.isEmpty()) nums.append(num.toDouble());
    while (!ops.isEmpty()) {
        double b = nums.takeLast();
        double a = nums.takeLast();
        QChar op = ops.takeLast();
        nums.append(applyOp(a, b, op));
    }

    return nums.isEmpty() ? 0.0 : nums.first();
}
