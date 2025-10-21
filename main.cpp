#include "widget.h"

#include "petwindows.h"
#include <QApplication>

int main(int argc, char* argv[])
{
    QApplication a(argc, argv);
    PetWindows w;
    w.show();
    return a.exec();
}
