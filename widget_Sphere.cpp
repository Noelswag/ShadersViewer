#include "widget_Sphere.h"
#include "ui_widget_Sphere.h"

WidgetSphere::WidgetSphere(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WidgetSphere)
{
    ui->setupUi(this);
}

WidgetSphere::~WidgetSphere()
{
    delete ui;
}

