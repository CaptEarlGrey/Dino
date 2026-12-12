#include "widget.h"
#include "dino.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Widget* myWidget = new Widget;
    dino* myDino = new dino;
    myWidget->dinoPtr = myDino;
    myDino->widgetPtr = myWidget;

    myWidget->show();
    return QApplication::exec();
}
