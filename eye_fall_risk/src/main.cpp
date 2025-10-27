#include <QApplication>
#include <QDebug>
#include <QDir>
#include <QStandardPaths>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("EyeFallRisk");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("EyeFallRisk Team");
    app.setOrganizationDomain("eyefallrisk.com");
    
    qDebug() << "Starting EyeFallRisk MVP...";
    qDebug() << "Qt Version:" << QT_VERSION_STR;
    qDebug() << "OpenCV Version:" << CV_VERSION;
    
    try {
        // Create and show main window
        qDebug() << "Creating MainWindow...";
        MainWindow window;
        qDebug() << "MainWindow created successfully";
        
        qDebug() << "Showing MainWindow...";
        window.show();
        qDebug() << "MainWindow shown successfully";
        
        qDebug() << "Application started successfully";
        
        return app.exec();
    } catch (const std::exception& e) {
        qDebug() << "Exception in main:" << e.what();
        return -1;
    } catch (...) {
        qDebug() << "Unknown exception in main";
        return -2;
    }
}