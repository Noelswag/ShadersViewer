#ifndef WIDGETSCENE_H
#define WIDGETSCENE_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class WidgetScene; }
QT_END_NAMESPACE

class WidgetScene : public QWidget
{
    Q_OBJECT

public:
    WidgetScene(QWidget *parent = nullptr);
    ~WidgetScene();

private:
    Ui::WidgetScene *ui;
};

#endif // WIDGETSCENE_H
