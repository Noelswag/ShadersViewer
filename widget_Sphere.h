#ifndef WIDGET_SPHERE_H
#define WIDGET_SPHERE_H



#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class WidgetSphere; }
QT_END_NAMESPACE

class WidgetSphere : public QWidget
{
    Q_OBJECT

public:
    WidgetSphere(QWidget *parent = nullptr);
    ~WidgetSphere();

private:
    Ui::WidgetSphere *ui;
};
#endif // WIDGET_SPHERE_H
