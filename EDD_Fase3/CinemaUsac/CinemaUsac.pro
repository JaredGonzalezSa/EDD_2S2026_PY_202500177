QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ../Vistas/paneladmin.cpp \
    ../Vistas/panelcliente.cpp \
    ../Vistas/panellogin.cpp \
    Estructuras/arbolavl.cpp \
    Estructuras/arbolb.cpp \
    Estructuras/listabeneficios.cpp \
    Estructuras/listapromociones.cpp \
    Estructuras/matrizdispersa.cpp \
    Estructuras/nodoavl.cpp \
    Estructuras/nodob.cpp \
    Estructuras/nodobeneficio.cpp \
    Estructuras/nodohash.cpp \
    Estructuras/nodomatriz.cpp \
    Estructuras/nodopromocion.cpp \
    Estructuras/tablahash.cpp \
    Modelos/beneficio.cpp \
    Modelos/cliente.cpp \
    Modelos/funcion.cpp \
    Modelos/gestorjson.cpp \
    Modelos/promocion.cpp \
    Modelos/reserva.cpp \
    main.cpp \
    mainwindow.cpp \
    Modelos/pelicula.cpp \
    Modelos/solicitud.cpp \
    Estructuras/nodobst.cpp \
    Estructuras/arbolbst.cpp \
    Estructuras/nodosolicitud.cpp \
    Estructuras/listasolicitudes.cpp \
    Estructuras/grafosedes.cpp \
    Modelos/sede.cpp \
    Modelos/transaccion.cpp \
    Estructuras/arbolmerkle.cpp \
    Estructuras/bloque.cpp \
    Estructuras/blockchain.cpp \
    Estructuras/compresorlzw.cpp \
    Modelos/gestorpersistenciaedd.cpp

HEADERS += \
    ../Vistas/paneladmin.h \
    ../Vistas/panelcliente.h \
    ../Vistas/panellogin.h \
    Estructuras/arbolavl.h \
    Estructuras/arbolb.h \
    Estructuras/listabeneficios.h \
    Estructuras/listapromociones.h \
    Estructuras/matrizdispersa.h \
    Estructuras/nodoavl.h \
    Estructuras/nodob.h \
    Estructuras/nodobeneficio.h \
    Estructuras/nodohash.h \
    Estructuras/nodomatriz.h \
    Estructuras/nodopromocion.h \
    Estructuras/tablahash.h \
    Modelos/beneficio.h \
    Modelos/cliente.h \
    Modelos/funcion.h \
    Modelos/gestorjson.h \
    Modelos/promocion.h \
    Modelos/reserva.h \
    mainwindow.h \
    Modelos/pelicula.h \
    Modelos/solicitud.h \
    Estructuras/nodobst.h \
    Estructuras/arbolbst.h \
    Estructuras/nodosolicitud.h \
    Estructuras/listasolicitudes.h \
    Estructuras/grafosedes.h \
    Modelos/sede.h \
    Modelos/transaccion.h \
    Estructuras/arbolmerkle.h \
    Estructuras/bloque.h \
    Estructuras/blockchain.h \
    Estructuras/compresorlzw.h \
    Modelos/gestorpersistenciaedd.h

FORMS += \
    ../Vistas/paneladmin.ui \
    ../Vistas/panelcliente.ui \
    ../Vistas/panellogin.ui \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

# Rutas de inclusion para que el compilador encuentre todos los .h
INCLUDEPATH += $$PWD
INCLUDEPATH += $$PWD/../Vistas
INCLUDEPATH += $$PWD/Modelos
INCLUDEPATH += $$PWD/Estructuras