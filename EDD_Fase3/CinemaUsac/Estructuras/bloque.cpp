#include "bloque.h"
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonDocument>

Bloque::Bloque() {
    index = 0;
    timestamp = QDateTime::currentDateTime().toString("dd-MM-yyyy::hh:mm:ss").toStdString();
    nonce = 0;
    capacidadTransacciones = 10;
    cantidadTransacciones = 0;
    transacciones = new Transaccion[capacidadTransacciones];
    rootMerkle = "0000";
    previousHash = "0000";
    hash = "";
    esValido = true;
    siguiente = nullptr;
}

Bloque::Bloque(int idx, string prevHash, string ts) {
    index = idx;
    previousHash = prevHash;
    if (ts.empty()) {
        timestamp = QDateTime::currentDateTime().toString("dd-MM-yyyy::hh:mm:ss").toStdString();
    } else {
        timestamp = ts;
    }
    nonce = 0;
    capacidadTransacciones = 10;
    cantidadTransacciones = 0;
    transacciones = new Transaccion[capacidadTransacciones];
    rootMerkle = "0000";
    hash = "";
    esValido = true;
    siguiente = nullptr;
}

Bloque::~Bloque() {
    if (transacciones) {
        delete[] transacciones;
        transacciones = nullptr;
    }
}

void Bloque::redimensionarTransacciones(int nuevaCapacidad) {
    if (nuevaCapacidad <= capacidadTransacciones) return;
    Transaccion* nuevoArr = new Transaccion[nuevaCapacidad];
    for (int i = 0; i < cantidadTransacciones; i++) {
        nuevoArr[i] = transacciones[i];
    }
    delete[] transacciones;
    transacciones = nuevoArr;
    capacidadTransacciones = nuevaCapacidad;
}

void Bloque::agregarTransaccion(const Transaccion& t) {
    if (cantidadTransacciones >= capacidadTransacciones) {
        redimensionarTransacciones(capacidadTransacciones * 2);
    }
    transacciones[cantidadTransacciones++] = t;
}

string Bloque::calcularHash() const {
    // HASH = SHA256(INDEX + TIMESTAMP + NONCE + ROOTMERKLE + PREVIOUSHASH)
    string data = to_string(index) + timestamp + to_string(nonce) + rootMerkle + previousHash;
    return ArbolMerkle::calcularSHA256(data);
}

void Bloque::minarBloque() {
    // 1. Construir árbol de Merkle sobre DATA para obtener ROOTMERKLE
    if (cantidadTransacciones > 0) {
        ArbolMerkle am;
        am.construir(transacciones, cantidadTransacciones);
        rootMerkle = am.getRootMerkle();
    } else {
        rootMerkle = "0000";
    }

    // 2. Iterar NONCE desde 0 hasta hallar 4 ceros de prefijo
    nonce = 0;
    while (true) {
        hash = calcularHash();
        if (hash.rfind("0000", 0) == 0) {
            break;
        }
        nonce++;
    }
    esValido = true;
}

bool Bloque::verificarIntegridadInterna() const {
    // 1. Recalcular Merkle Root de transacciones
    if (cantidadTransacciones > 0) {
        ArbolMerkle am;
        am.construir(transacciones, cantidadTransacciones);
        string merkleCalculado = am.getRootMerkle();
        if (merkleCalculado != rootMerkle) {
            return false;
        }
    } else {
        if (rootMerkle != "0000" && rootMerkle != "") {
            return false;
        }
    }

    // 2. Recalcular Hash
    string hashCalculado = calcularHash();
    if (hashCalculado != hash) {
        return false;
    }

    // 3. Verificar prueba de trabajo (prefijo "0000")
    if (hash.rfind("0000", 0) != 0) {
        return false;
    }

    return true;
}

QJsonObject Bloque::toJsonObject() const {
    QJsonObject obj;
    obj["INDEX"] = index;
    obj["TIMESTAMP"] = QString::fromStdString(timestamp);
    obj["NONCE"] = (qint64)nonce;

    QJsonArray dataArr;
    for (int i = 0; i < cantidadTransacciones; i++) {
        dataArr.append(transacciones[i].toJsonObject());
    }
    obj["DATA"] = dataArr;
    obj["ROOTMERKLE"] = QString::fromStdString(rootMerkle);
    obj["PREVIOUSHASH"] = QString::fromStdString(previousHash);
    obj["HASH"] = QString::fromStdString(hash);

    return obj;
}

Bloque* Bloque::fromJsonObject(const QJsonObject& obj) {
    int idx = obj["INDEX"].toInt();
    string ts = obj["TIMESTAMP"].toString().toStdString();
    long long n = (long long)obj["NONCE"].toDouble();
    string rMerkle = obj["ROOTMERKLE"].toString().toStdString();
    string pHash = obj["PREVIOUSHASH"].toString().toStdString();
    string h = obj["HASH"].toString().toStdString();

    Bloque* b = new Bloque(idx, pHash, ts);
    b->nonce = n;
    b->rootMerkle = rMerkle;
    b->hash = h;

    QJsonArray dataArr = obj["DATA"].toArray();
    for (const QJsonValue& val : dataArr) {
        b->agregarTransaccion(Transaccion::fromJsonObject(val.toObject()));
    }

    return b;
}

bool Bloque::guardarEnArchivo(const QString& rutaArchivo) const {
    QFileInfo fi(rutaArchivo);
    QDir().mkpath(fi.absolutePath());

    QFile file(rutaArchivo);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }
    QJsonDocument doc(toJsonObject());
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}

Bloque* Bloque::cargarDesdeArchivo(const QString& rutaArchivo) {
    QFile file(rutaArchivo);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return nullptr;
    }
    QByteArray bytes = file.readAll();
    file.close();

    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(bytes, &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        return nullptr;
    }
    return fromJsonObject(doc.object());
}
