#ifndef LAUNCHER_H
#define LAUNCHER_H

#include <QWidget>
#include <widget_Model.h>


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
    WidgetModel w;

public slots:
    void openModelViewer();
};

#endif // LAUNCHER_H
