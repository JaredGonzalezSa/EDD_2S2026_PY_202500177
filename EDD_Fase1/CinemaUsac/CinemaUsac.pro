QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ../Vistas/panellogin.cpp \
    Estructuras/listabeneficios.cpp \
    Estructuras/listapromociones.cpp \
    Estructuras/matrizdispersa.cpp \
    Estructuras/nodobeneficio.cpp \
    Estructuras/nodomatriz.cpp \
    Estructuras/nodopromocion.cpp \
    Modelos/beneficio.cpp \
    Modelos/promocion.cpp \
    main.cpp \
    mainwindow.cpp \
    Modelos/pelicula.cpp \
    Modelos/solicitud.cpp \
    Estructuras/nodobst.cpp \
    Estructuras/arbolbst.cpp \
    Estructuras/nodosolicitud.cpp \
    Estructuras/listasolicitudes.cpp

HEADERS += \
    ../Vistas/panellogin.h \
    Estructuras/listabeneficios.h \
    Estructuras/listapromociones.h \
    Estructuras/matrizdispersa.h \
    Estructuras/nodobeneficio.h \
    Estructuras/nodomatriz.h \
    Estructuras/nodopromocion.h \
    Modelos/beneficio.h \
    Modelos/promocion.h \
    mainwindow.h \
    Modelos/pelicula.h \
    Modelos/solicitud.h \
    Estructuras/nodobst.h \
    Estructuras/arbolbst.h \
    Estructuras/nodosolicitud.h \
    Estructuras/listasolicitudes.h

FORMS += \
    ../Vistas/panellogin.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
