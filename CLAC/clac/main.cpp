#include <QApplication>
#include "dialog.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    Dialog w;
    w.setWindowTitle("Qt 計算機");
    w.show();
    return a.exec();
}
