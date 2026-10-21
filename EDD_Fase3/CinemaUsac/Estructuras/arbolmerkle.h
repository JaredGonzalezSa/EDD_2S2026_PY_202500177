#ifndef ARBOLMERKLE_H
#define ARBOLMERKLE_H

#include <string>
#include <QString>
#include "../Modelos/transaccion.h"

using namespace std;

struct NodoMerkle {
    string hash;
    Transaccion transaccion;
    bool esHoja;
    NodoMerkle* izquierda;
    NodoMerkle* derecha;

    NodoMerkle(string h, bool hoja = false) 
        : hash(h), esHoja(hoja), izquierda(nullptr), derecha(nullptr) {}
};

class ArbolMerkle {
private:
    NodoMerkle* raiz;
    int cantidadHojas;

    void destruirRecursivo(NodoMerkle* nodo);
    void generarDotRecursivo(NodoMerkle* nodo, QString& dot, int& contador) const;

public:
    ArbolMerkle();
    ~ArbolMerkle();

    static string calcularSHA256(const string& input);
    
    // Construye el árbol a partir de un arreglo dinámico de transacciones
    void construir(Transaccion* transacciones, int n);
    
    string getRootMerkle() const;
    NodoMerkle* getRaiz() const;
    int getCantidadHojas() const;
    void limpiar();

    // Genera el código Graphviz DOT
    QString generarDot() const;
};

#endif // ARBOLMERKLE_H
