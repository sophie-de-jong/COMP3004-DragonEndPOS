#include "MainWindow.h"
#include "MainControl.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainControl main;
    MainWindow w(main);
    w.show();

    return a.exec();
}
