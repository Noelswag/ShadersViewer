#include "widget_Scene.h"
#include "ui_widget_Scene.h"


WidgetScene::WidgetScene(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WidgetScene)
{
    ui->setupUi(this);
}

WidgetScene::~WidgetScene()
{
    delete ui;
}
