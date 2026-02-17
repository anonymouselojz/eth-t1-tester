/**
 * @file main.cpp
 * @brief Application entry point
 */

#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    app.setApplicationName("ETH-T1 Tester");
    app.setOrganizationName("ETH-T1");
    app.setApplicationVersion("1.0.0");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
