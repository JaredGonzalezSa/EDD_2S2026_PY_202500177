#ifndef TRANSACCION_H
#define TRANSACCION_H

#include <string>
#include <QString>
#include <QJsonObject>

using namespace std;

class Transaccion {
public:
    string codigo_transaccion; // Ej: "T001"
    string codigo_reserva;     // Ej: "R001"
    string id_cliente;         // Ej: "U001"
    string codigo_funcion;     // Ej: "F001"
    int fila;
    int columna;
    double monto;              // Precio fijo Q45.0
    string metodo_pago;        // "Tarjeta" o "Efectivo"
    string fecha_pago;         // "DD-MM-AAAA" o "YYYY-MM-DD"
    string estado;             // "PAGADA" / "CANCELADA"

    Transaccion();
    Transaccion(string codTrans, string codRes, string idCli, string codFunc, 
                int f, int c, double m, string metodo, string fecha, string est = "PAGADA");

    QJsonObject toJsonObject() const;
    static Transaccion fromJsonObject(const QJsonObject& obj);
    string serializarParaHash() const;
};

#endif // TRANSACCION_H
