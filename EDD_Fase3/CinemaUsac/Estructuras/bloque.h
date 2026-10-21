#ifndef BLOQUE_H
#define BLOQUE_H

#include <string>
#include <QString>
#include <QJsonObject>
#include <QJsonArray>
#include "../Modelos/transaccion.h"
#include "arbolmerkle.h"

using namespace std;

class Bloque {
public:
    int index;
    string timestamp;       // Formato: "DD-MM-AAAA::HH:MM:SS"
    long long nonce;
    Transaccion* transacciones;
    int cantidadTransacciones;
    int capacidadTransacciones;
    string rootMerkle;
    string previousHash;
    string hash;

    bool esValido;          // Flag de auditoría: verde (true) o rojo (false)
    Bloque* siguiente;      // Puntero para la lista enlazada de la Blockchain

    Bloque();
    Bloque(int idx, string prevHash, string ts = "");
    ~Bloque();

    void agregarTransaccion(const Transaccion& t);
    void redimensionarTransacciones(int nuevaCapacidad);

    // Calcula el hash con la fórmula exacta del enunciado:
    // HASH = SHA256(INDEX + TIMESTAMP + NONCE + ROOTMERKLE + PREVIOUSHASH)
    string calcularHash() const;

    // Ejecuta la Prueba de Trabajo (PoW) iterando NONCE desde 0 hasta hallar 4 ceros ("0000...")
    void minarBloque();

    // Valida internamente el árbol de Merkle, la fórmula y el prefijo de 4 ceros
    bool verificarIntegridadInterna() const;

    QJsonObject toJsonObject() const;
    static Bloque* fromJsonObject(const QJsonObject& obj);

    bool guardarEnArchivo(const QString& rutaArchivo) const;
    static Bloque* cargarDesdeArchivo(const QString& rutaArchivo);
};

#endif // BLOQUE_H
