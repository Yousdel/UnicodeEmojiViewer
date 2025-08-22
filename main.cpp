#include "emojisviewer.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    EmojisViewer w;
    w.resize(1100, 700);
    w.show();
    return a.exec();
}
