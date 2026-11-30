#include "mainwindow.hpp"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    QCoreApplication::setOrganizationName("DAA Project 49");
    QCoreApplication::setApplicationName("RestaurantFlow");
    QFont font("Segoe UI", 10);app.setFont(font);
    MainWindow window;
    window.show();
    return app.exec();
}
