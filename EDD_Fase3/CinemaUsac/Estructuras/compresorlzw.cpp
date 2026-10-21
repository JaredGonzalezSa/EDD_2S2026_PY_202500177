#include "compresorlzw.h"
#include <QFile>
#include <QDataStream>

QByteArray CompresorLZW::comprimir(const QString& texto) {
    if (texto.isEmpty()) {
        QByteArray vacio;
        QDataStream out(&vacio, QIODevice::WriteOnly);
        out.writeRawData("EDD_LZW", 7);
        out << (quint16)1;
        out << (quint32)0;
        return vacio;
    }

    QByteArray bytes = texto.toUtf8();
    
    // Inicializar diccionario con los 256 bytes individuales (0..255)
    QHash<QByteArray, quint32> diccionario;
    for (int i = 0; i < 256; i++) {
        diccionario.insert(QByteArray(1, (char)i), (quint32)i);
    }
    quint32 siguienteCodigo = 256;

    QList<quint32> codigosComprimidos;
    QByteArray w = "";

    for (int i = 0; i < bytes.size(); i++) {
        char c = bytes.at(i);
        QByteArray wc = w;
        wc.append(c);

        if (diccionario.contains(wc)) {
            w = wc;
        } else {
            codigosComprimidos.append(diccionario.value(w));
            diccionario.insert(wc, siguienteCodigo++);
            w = QByteArray(1, c);
        }
    }

    if (!w.isEmpty()) {
        codigosComprimidos.append(diccionario.value(w));
    }

    // Empaquetar en formato binario con encabezado de control
    QByteArray salida;
    QDataStream out(&salida, QIODevice::WriteOnly);
    out.setByteOrder(QDataStream::BigEndian);

    out.writeRawData("EDD_LZW", 7);
    out << (quint16)1; // Versión de formato
    out << (quint32)codigosComprimidos.size();

    for (int i = 0; i < codigosComprimidos.size(); i++) {
        out << codigosComprimidos[i];
    }

    return salida;
}

QString CompresorLZW::descomprimir(const QByteArray& datosComprimidos) {
    if (datosComprimidos.size() < 13) {
        return "";
    }

    QDataStream in(datosComprimidos);
    in.setByteOrder(QDataStream::BigEndian);

    char magico[8] = {0};
    in.readRawData(magico, 7);
    if (QString::fromLatin1(magico, 7) != "EDD_LZW") {
        return ""; // Formato incompatible
    }

    quint16 version;
    quint32 cantidadCodigos;
    in >> version;
    in >> cantidadCodigos;

    if (cantidadCodigos == 0) {
        return "";
    }

    QList<quint32> codigos;
    codigos.reserve(cantidadCodigos);
    for (quint32 i = 0; i < cantidadCodigos; i++) {
        quint32 c;
        in >> c;
        codigos.append(c);
    }

    if (codigos.isEmpty()) {
        return "";
    }

    // Inicializar diccionario inverso (código -> secuencia de bytes)
    QHash<quint32, QByteArray> diccionario;
    for (int i = 0; i < 256; i++) {
        diccionario.insert((quint32)i, QByteArray(1, (char)i));
    }
    quint32 siguienteCodigo = 256;

    // Descompresión LZW
    quint32 oldCode = codigos[0];
    if (!diccionario.contains(oldCode)) {
        return "";
    }

    QByteArray w = diccionario.value(oldCode);
    QByteArray resultado = w;

    for (int i = 1; i < codigos.size(); i++) {
        quint32 newCode = codigos[i];
        QByteArray entry;

        if (diccionario.contains(newCode)) {
            entry = diccionario.value(newCode);
        } else if (newCode == siguienteCodigo) {
            // Caso especial LZW (w + primer carácter de w)
            entry = w;
            entry.append(w.at(0));
        } else {
            return ""; // Error en flujo LZW
        }

        resultado.append(entry);

        QByteArray nuevaEntrada = w;
        nuevaEntrada.append(entry.at(0));
        diccionario.insert(siguienteCodigo++, nuevaEntrada);

        w = entry;
    }

    return QString::fromUtf8(resultado);
}

bool CompresorLZW::guardarArchivoEDD(const QString& rutaArchivo, const QString& textoEnRAM) {
    QByteArray datosComprimidos = comprimir(textoEnRAM);
    QFile archivo(rutaArchivo);
    if (!archivo.open(QIODevice::WriteOnly)) {
        return false;
    }
    qint64 escritos = archivo.write(datosComprimidos);
    archivo.close();
    return (escritos == datosComprimidos.size());
}

QString CompresorLZW::cargarArchivoEDD(const QString& rutaArchivo, bool* ok) {
    QFile archivo(rutaArchivo);
    if (!archivo.open(QIODevice::ReadOnly)) {
        if (ok) *ok = false;
        return "";
    }
    QByteArray datos = archivo.readAll();
    archivo.close();

    QString texto = descomprimir(datos);
    if (ok) {
        *ok = (!texto.isEmpty() || datos.size() >= 13);
    }
    return texto;
}

double CompresorLZW::calcularPorcentajeAhorro(int tamanoOriginal, int tamanoComprimido) {
    if (tamanoOriginal <= 0) return 0.0;
    double diff = (double)(tamanoOriginal - tamanoComprimido);
    double ratio = (diff / (double)tamanoOriginal) * 100.0;
    return (ratio < 0.0) ? 0.0 : ratio;
}
