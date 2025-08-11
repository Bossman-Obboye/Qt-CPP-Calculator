#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Set application style and font
    QApplication::setStyle("Fusion");
    QFont appFont("Segoe UI", 10);
    QApplication::setFont(appFont);

    MainWindow mainWindow;
    mainWindow.show();

    return app.exec();
}
