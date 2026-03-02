#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 设置深色调主题色调
    QPalette pal = qApp->palette();
    pal.setColor(QPalette::Window, QColor(45, 45, 45));
    pal.setColor(QPalette::WindowText, Qt::white);
    qApp->setPalette(pal);

    MainWindow w;
    w.show();
    return a.exec();
}
