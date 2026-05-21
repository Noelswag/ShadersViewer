QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++14
#INCLUDEPATH+=C:\Qt\Qt5.12.12\Tools\glm-master
INCLUDEPATH+=C:\Qt\Tools\glm
# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    camera.cpp \
    main.cpp \
    model.cpp \
    modelinstance.cpp \
    modelresource.cpp \
    myglwidgetmodel.cpp \
    myglwidgetscene.cpp \
    myglwidgetspheres.cpp \
    scene.cpp \
    widget_Launcher.cpp \
    widget_Model.cpp \
    widget_Scene.cpp \
    widget_Sphere.cpp

HEADERS += \
    camera.h \
    model.h \
    modelinstance.h \
    modelresource.h \
    myglwidgetmodel.h \
    myglwidgetscene.h \
    myglwidgetspheres.h \
    scene.h \
    widget_Launcher.h \
    widget_Model.h \
    widget_Scene.h \
    widget_Sphere.h

FORMS += \
    widget_Launcher.ui \
    widget_Model.ui \
    widget_Scene.ui \
    widget_Sphere.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resources.qrc

DISTFILES += \
    deferred_light.frag \
    deferred_light.vert \
    fragment.frag \
    fragmentIDI.frag \
    fragment_sphere.frag \
    fragment_sphere_Exam.frag \
    gbuffer.frag \
    gbuffer.vert \
    model.frag \
    model.vert \
    vertex.vert \
    vertexIDI.vert
