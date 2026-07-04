#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication proteus(argc, argv);

    MainWindow w;
    w.show(); // نمایش پنجره اصلی

    return proteus.exec();//باز ماندن پنجره تا زمانی که کاربر پنجره را بندد
}