#include <QApplication>

#include <gui/main_window.hpp>

namespace bevel
{

static int run(int argc, char* argv[])
{
    QApplication app(argc, argv);

    BMainWindow window;
    window.showMaximized();

    return app.exec();
}

} // namespace bevel

int main(int argc, char* argv[])
{
    return bevel::run(argc, argv);
}
