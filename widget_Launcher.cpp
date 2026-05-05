#include "widget_Launcher.h"
#include "ui_widget_Launcher.h"

Launcher::Launcher(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Launcher)
{
    ui->setupUi(this);
}

Launcher::~Launcher()
{
    delete ui;
}

void Launcher::openSphereViewer()
{
    s.show();
}

void Launcher::openModelViewer()
{
    m.show();
}

void Launcher::openSceneViewer()
{
    sc.show();
}
