#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include "bloque.h"
#include "tablahash.h"
#include <QString>
#include <QDir>

class Blockchain {
private:
    Bloque* cabeza;          // Apunta al bloque más reciente (insertados por delante)
    int totalBloques;
    QString rutaCarpetaBlocks;

    // Buffer temporal de transacciones pendientes en memoria
    Transaccion* transaccionesPendientes;
    int cantidadPendientes;
    int capacidadPendientes;

    void redimensionarPendientes(int nuevaCapacidad);

public:
    Blockchain(QString rutaBase = "");
    ~Blockchain();

    // Obtener ruta absoluta de la carpeta blocks/
    QString getRutaBlocks() const;
    void setRutaBlocks(const QString& ruta);

    // Gestión del buffer de transacciones pendientes
    void encolarTransaccion(const Transaccion& t);
    int getCantidadPendientes() const;
    Transaccion* getTransaccionesPendientes() const;
    void limpiarPendientes();

    // Inserción en la lista enlazada (por delante)
    void insertarPorDelante(Bloque* nuevoBloque);

    // Obtener el bloque más reciente (o nullptr si está vacía)
    Bloque* getUltimoBloque() const;

    // Obtener el último bloque NO manipulado / íntegro
    Bloque* getUltimoBloqueValido() const;

    // Buscar un bloque por su índice
    Bloque* buscarBloquePorIndex(int index) const;

    // Generar nuevo bloque (minado con PoW y guardado en disco)
    // Retorna el bloque generado, o nullptr si hubo error
    Bloque* generarNuevoBloque();

    // Carga todos los bloques desde la carpeta blocks/ y audita la cadena
    void cargarYAuditarDesdeDisco();

    // Reconstruye la Tabla Hash de reservas a partir de todos los bloques válidos
    void reconstruirTablaHash(TablaHash* tablaHash);

    // Reportes
    QString generarDotBlockchain() const;
    QString generarDotMerkleBloque(int indexBloque) const;

    // Resumen de ventas del último bloque válido
    bool obtenerResumenVentas(int& totalBoletos, double& montoTotal, QString& desglose) const;

    // Búsqueda de transacción para comprobante
    bool buscarTransaccion(const string& codTrans, Transaccion& transEncontrada, int& indexBloque, string& hashBloque) const;

    int getTotalBloques() const { return totalBloques; }
};

#endif // BLOCKCHAIN_H
