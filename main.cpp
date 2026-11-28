#include <QApplication>

#include "formwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    FormWindow window;
    window.show();

    // Цикл событий обязателен (ЛР3): без него resizeEvent не будет доставляться
    // при перетаскивании границы окна, и адаптивность «не заработает» в рантайме.
    return app.exec();
}
