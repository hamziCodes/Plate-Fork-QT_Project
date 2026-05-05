#include "dialog.h"
#include "logo_timeddialog.h"

#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //Dialog w;
    logo_timedDialog w;
    w.show();
    return a.exec();
}
