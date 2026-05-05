#ifndef WIDGET_LAUNCHER_H
#define WIDGET_LAUNCHER_H

#include <QWidget>
#include <widget_Sphere.h>
#include <widget_Model.h>
#include <widget_Scene.h>


QT_BEGIN_NAMESPACE
namespace Ui { class Launcher; }
QT_END_NAMESPACE

class Launcher : public QWidget
{
    Q_OBJECT

public:
    Launcher(QWidget *parent = nullptr);
    ~Launcher();

private:
    Ui::Launcher *ui;
    WidgetSphere s;
    WidgetModel m;
    WidgetScene sc;

public slots:
    void openSphereViewer();
    void openModelViewer();
    void openSceneViewer();
};

#endif // WIDGET_LAUNCHER_H
