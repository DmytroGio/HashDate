#include <QApplication>
#include <QIcon>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Set application icon
    app.setWindowIcon(QIcon(":/HashDate-icon.ico"));

    MainWindow window;
    window.show();
    return app.exec();
}
