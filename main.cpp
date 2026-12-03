#include <QApplication>
#include "mainwindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("MusicScore");
    app.setOrganizationName("MusicScore");

    MainWindow w;
    w.show();
    return app.exec();
}
