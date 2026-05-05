#include "widget_Model.h"
#include "ui_widget_Model.h"

WidgetModel::WidgetModel(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::WidgetModel)
{
    ui->setupUi(this);
}

WidgetModel::~WidgetModel()
{
    delete ui;
}

