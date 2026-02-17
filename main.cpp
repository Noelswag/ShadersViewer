#include "widget.h"

#include <QApplication>

#include <QPushButton>

#include <glm/glm.hpp>

#include <QFrame>
int main(int argc, char *argv[])

{

    QApplication a(argc, argv);
    QFrame f(0,NULL);
    QPushButton hello("Hello Qt", &f);
    glm::vec3 v(1.0,1.0,1.0), w;
    w=3.0f*v;
    a.connect(&hello, SIGNAL(clicked()), &f, SLOT(close()));
    hello.resize(100,30);
    f.show();

return a.exec();

}
