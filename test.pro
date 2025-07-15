#QT -= gui
QT += gui network core

CONFIG += c++11 c++17 # console
CONFIG -= app_bundle

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
        derivedclass.cpp \
        enotifier.cpp \
        etabwidget.cpp \
        main.cpp \
        mainwindow.cpp \
        valueclass.cpp \
        virtualbaseclass.cpp \
        slideframe/slideframe.cpp \
        slideframe/animation.cpp \
        slideframe/frameanimation.cpp \
        slideframe/frameslideanimator.cpp \
        slideframe/frameslidedecorator.cpp \
        slideframe/slideanimator.cpp \
        slideframe/slideforegrounddecorator.cpp

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

HEADERS += \
    derivedclass.h \
    enotifier.h \
    etabwidget.h \
    mainwindow.h \
    valueclass.h \
    virtualbaseclass.h \
    slideframe/slideframe.h \
    slideframe/animation.h \
    slideframe/frameanimation.h \
    slideframe/frameslideanimator.h \
    slideframe/frameslidedecorator.h \
    slideframe/slideanimator.h \
    slideframe/slideforegrounddecorator.h \
    slideframe/abstractanimator.h \
    slideframe/sa.h


QT += widgets

RESOURCES += \
    images.qrc
