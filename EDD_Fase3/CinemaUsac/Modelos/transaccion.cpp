#include "transaccion.h"
#include <QCryptographicHash>

Transaccion::Transaccion() {
    codigo_transaccion = "";
    codigo_reserva = "";
    id_cliente = "";
    codigo_funcion = "";
    fila = 0;
    columna = 0;
    monto = 45.0;
    metodo_pago = "Tarjeta";
    fecha_pago = "";
    estado = "PAGADA";
}

Transaccion::Transaccion(string codTrans, string codRes, string idCli, string codFunc, 
                         int f, int c, double m, string metodo, string fecha, string est) {
    codigo_transaccion = codTrans;
    codigo_reserva = codRes;
    id_cliente = idCli;
    codigo_funcion = codFunc;
    fila = f;
    columna = c;
    monto = m;
    metodo_pago = metodo;
    fecha_pago = fecha;
    estado = est;
}

QJsonObject Transaccion::toJsonObject() const {
    QJsonObject obj;
    obj["codigo_transaccion"] = QString::fromStdString(codigo_transaccion);
    obj["codigo_reserva"] = QString::fromStdString(codigo_reserva);
    obj["id_cliente"] = QString::fromStdString(id_cliente);
    obj["codigo_funcion"] = QString::fromStdString(codigo_funcion);
    obj["fila"] = fila;
    obj["columna"] = columna;
    obj["monto"] = monto;
    obj["metodo_pago"] = QString::fromStdString(metodo_pago);
    obj["fecha_pago"] = QString::fromStdString(fecha_pago);
    return obj;
}

Transaccion Transaccion::fromJsonObject(const QJsonObject& obj) {
    Transaccion t;
    t.codigo_transaccion = obj["codigo_transaccion"].toString().toStdString();
    t.codigo_reserva = obj["codigo_reserva"].toString().toStdString();
    t.id_cliente = obj["id_cliente"].toString().toStdString();
    t.codigo_funcion = obj["codigo_funcion"].toString().toStdString();
    t.fila = obj["fila"].toInt();
    t.columna = obj["columna"].toInt();
    t.monto = obj["monto"].toDouble(45.0);
    t.metodo_pago = obj["metodo_pago"].toString("Tarjeta").toStdString();
    t.fecha_pago = obj["fecha_pago"].toString().toStdString();
    t.estado = "PAGADA";
    return t;
}

string Transaccion::serializarParaHash() const {
    return codigo_transaccion + codigo_reserva + id_cliente + codigo_funcion +
           to_string(fila) + to_string(columna) +
           QString::number(monto, 'f', 1).toStdString() +
           metodo_pago + fecha_pago;
}
