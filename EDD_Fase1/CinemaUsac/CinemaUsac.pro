QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    arbolbst.cpp \
    listasolicitudes.cpp \
    main.cpp \
    mainwindow.cpp \
    nodobst.cpp \
    nodosolicitud.cpp \
    pelicula.cpp \
    solicitud.cpp

HEADERS += \
    arbolbst.h \
    listasolicitudes.h \
    mainwindow.h \
    nodobst.h \
    nodosolicitud.h \
    pelicula.h \
    solicitud.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
