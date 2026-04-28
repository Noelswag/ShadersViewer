#include "launcher.h"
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


void Launcher::openModelViewer()
{
    w.show();
}
