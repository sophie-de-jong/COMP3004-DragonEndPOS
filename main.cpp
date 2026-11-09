#include "MainWindow.h"
#include "LoginControl.h"
#include "CafeMenu.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    LoginControl loginControl;
    CafeMenu cafe(loginControl.getAccounts());

    //injects into the Boundary
    MainWindow w(&loginControl, &cafe);
    w.show();

    return a.exec();
}
