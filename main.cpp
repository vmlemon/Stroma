#include <QtGui/QApplication>
#include "stroma.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Stroma w;
    w.show();

    return a.exec();
}
