#ifndef WIDGET_MODEL_H
#define WIDGET_MODEL_H

#include <QWidget>
#include "ui_widget_Model.h"



QT_BEGIN_NAMESPACE
namespace Ui { class WidgetModel; }
QT_END_NAMESPACE

class WidgetModel : public QWidget
{
    Q_OBJECT

public:
    WidgetModel(QWidget *parent = nullptr);
    ~WidgetModel();

private:
    Ui::WidgetModel *ui;
};
#endif // WIDGET_MODEL_H
