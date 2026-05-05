

#include <QApplication>

#include "widget_Model.h"

#include "widget_Launcher.h"

#include <QSurfaceFormat>

int main(int argc, char *argv[])

{

QApplication a(argc, argv);

QSurfaceFormat f;

f.setVersion(4,3);

f.setProfile(QSurfaceFormat::CoreProfile);

QSurfaceFormat::setDefaultFormat(f);

WidgetModel w;

Launcher l;

l.show();

return a.exec();

}
