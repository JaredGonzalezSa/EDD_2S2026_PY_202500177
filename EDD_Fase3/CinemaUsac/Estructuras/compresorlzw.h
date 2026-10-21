#ifndef COMPRESORLZW_H
#define COMPRESORLZW_H

#include <QString>
#include <QByteArray>
#include <QHash>

class CompresorLZW {
public:
    // Comprime una cadena de texto en memoria a formato binario LZW
    static QByteArray comprimir(const QString& texto);

    // Descomprime un arreglo de bytes LZW a la cadena de texto original
    static QString descomprimir(const QByteArray& datosComprimidos);

    // Guarda una cadena de texto en memoria directamente en un archivo .edd comprimido
    static bool guardarArchivoEDD(const QString& rutaArchivo, const QString& textoEnRAM);

    // Lee un archivo .edd comprimido y retorna la cadena de texto descomprimida en memoria
    static QString cargarArchivoEDD(const QString& rutaArchivo, bool* ok = nullptr);

    // Obtener porcentaje de reducción de tamaño
    static double calcularPorcentajeAhorro(int tamanoOriginal, int tamanoComprimido);
};

#endif // COMPRESORLZW_H
