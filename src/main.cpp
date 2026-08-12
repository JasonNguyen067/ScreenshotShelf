#include <QApplication>
#include <QLabel>

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    QApplication::setOrganizationName("YourName");
    QApplication::setApplicationName("ScreenshotShelf");

    QLabel label("ScreenshotShelf is running");
    label.resize(320, 100);
    label.show();

    return app.exec();
}