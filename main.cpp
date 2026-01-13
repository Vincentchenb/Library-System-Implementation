//#include "mainwindow.h"

#include <QApplication>

#include "loginwindow.h"
#include "library.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    LoginWindow w;
    Library::instance().initLib();
    w.show();
    return a.exec();
}
