QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++14
INCLUDEPATH+=C:/Qt/Qt5.12.12/Tools/glm-master

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    camera.cpp \
    launcher.cpp \
    main.cpp \
    model.cpp \
    modelobj.cpp \
    myglwidget.cpp \
    scene.cpp \
    widget.cpp

HEADERS += \
    camera.h \
    launcher.h \
    model.h \
    modelobj.h \
    myglwidget.h \
    scene.h \
    widget.h

FORMS += \
    widget.ui \
    widget_Launcher.ui

TRANSLATIONS += \
    ShadersViewer_en_GB.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

DISTFILES += \
    fragment.frag \
    fragment_sphere.frag \
    fragment_sphere_Exam.frag \
    model.frag \
    model.vert \
    vertex.vert
