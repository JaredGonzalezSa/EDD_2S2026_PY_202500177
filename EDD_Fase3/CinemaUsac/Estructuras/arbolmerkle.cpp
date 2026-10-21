#include "arbolmerkle.h"
#include <QCryptographicHash>
#include <QByteArray>

ArbolMerkle::ArbolMerkle() {
    raiz = nullptr;
    cantidadHojas = 0;
}

ArbolMerkle::~ArbolMerkle() {
    limpiar();
}

void ArbolMerkle::limpiar() {
    destruirRecursivo(raiz);
    raiz = nullptr;
    cantidadHojas = 0;
}

void ArbolMerkle::destruirRecursivo(NodoMerkle* nodo) {
    if (!nodo) return;
    destruirRecursivo(nodo->izquierda);
    destruirRecursivo(nodo->derecha);
    delete nodo;
}

string ArbolMerkle::calcularSHA256(const string& input) {
    QByteArray ba = QCryptographicHash::hash(QByteArray::fromStdString(input), QCryptographicHash::Sha256);
    return ba.toHex().toStdString();
}

void ArbolMerkle::construir(Transaccion* transacciones, int n) {
    limpiar();
    if (!transacciones || n <= 0) {
        return;
    }
    cantidadHojas = n;

    // Caso especial 1 transacción: duplicamos la hoja para tener par
    if (n == 1) {
        string h = calcularSHA256(transacciones[0].serializarParaHash());
        NodoMerkle* l = new NodoMerkle(h, true);
        l->transaccion = transacciones[0];

        NodoMerkle* r = new NodoMerkle(h, true);
        r->transaccion = transacciones[0];

        string rootH = calcularSHA256(l->hash + r->hash);
        raiz = new NodoMerkle(rootH, false);
        raiz->izquierda = l;
        raiz->derecha = r;
        return;
    }

    // Paso 1: Crear las hojas
    int tamanoActual = n;
    // Si es impar, duplicaremos la última hoja para balancear los pares
    int tamanoAjustado = (tamanoActual % 2 != 0) ? tamanoActual + 1 : tamanoActual;
    NodoMerkle** nivelActual = new NodoMerkle*[tamanoAjustado];

    for (int i = 0; i < tamanoActual; i++) {
        string h = calcularSHA256(transacciones[i].serializarParaHash());
        nivelActual[i] = new NodoMerkle(h, true);
        nivelActual[i]->transaccion = transacciones[i];
    }
    if (tamanoActual % 2 != 0) {
        // Duplicar la última hoja
        string hUltimo = nivelActual[tamanoActual - 1]->hash;
        nivelActual[tamanoActual] = new NodoMerkle(hUltimo, true);
        nivelActual[tamanoActual]->transaccion = transacciones[tamanoActual - 1];
        tamanoActual = tamanoAjustado;
    }

    // Paso 2: Construir niveles hacia arriba hasta llegar a la raíz
    while (tamanoActual > 1) {
        int tamanoSiguiente = tamanoActual / 2;
        int tamanoSiguienteAjustado = (tamanoSiguiente > 1 && tamanoSiguiente % 2 != 0) 
                                      ? tamanoSiguiente + 1 : tamanoSiguiente;

        NodoMerkle** nivelSiguiente = new NodoMerkle*[tamanoSiguienteAjustado];

        for (int i = 0; i < tamanoSiguiente; i++) {
            NodoMerkle* izq = nivelActual[i * 2];
            NodoMerkle* der = nivelActual[i * 2 + 1];

            string hashCombinado = calcularSHA256(izq->hash + der->hash);
            NodoMerkle* padre = new NodoMerkle(hashCombinado, false);
            padre->izquierda = izq;
            padre->derecha = der;

            nivelSiguiente[i] = padre;
        }

        // Si el siguiente nivel es impar (y mayor a 1), duplicamos el último nodo padre
        if (tamanoSiguiente > 1 && tamanoSiguiente % 2 != 0) {
            NodoMerkle* ultimoPadre = nivelSiguiente[tamanoSiguiente - 1];
            // Creamos un clon para mantener la estructura binaria completa
            NodoMerkle* clon = new NodoMerkle(ultimoPadre->hash, false);
            clon->izquierda = ultimoPadre->izquierda;
            clon->derecha = ultimoPadre->derecha;
            nivelSiguiente[tamanoSiguiente] = clon;
            tamanoSiguiente = tamanoSiguienteAjustado;
        }

        delete[] nivelActual;
        nivelActual = nivelSiguiente;
        tamanoActual = tamanoSiguiente;
    }

    raiz = nivelActual[0];
    delete[] nivelActual;
}

string ArbolMerkle::getRootMerkle() const {
    if (!raiz) return "";
    return raiz->hash;
}

NodoMerkle* ArbolMerkle::getRaiz() const {
    return raiz;
}

int ArbolMerkle::getCantidadHojas() const {
    return cantidadHojas;
}

void ArbolMerkle::generarDotRecursivo(NodoMerkle* nodo, QString& dot, int& contador) const {
    if (!nodo) return;

    int idActual = contador++;
    QString hashCorto = QString::fromStdString(nodo->hash).left(16) + "...";

    if (nodo == raiz) {
        dot += QString("    n%1 [shape=box, style=\"filled,rounded\", fillcolor=\"#FFF2CC\", color=\"#D6B656\", penwidth=2, margin=\"0.2,0.15\", label=\"Top Hash (ROOTMERKLE)\\n%2\"];\n")
                   .arg(idActual).arg(hashCorto);
    } else if (nodo->esHoja) {
        dot += QString("    n%1 [shape=box, style=\"filled,rounded\", fillcolor=\"#D5E8D4\", color=\"#82B366\", penwidth=1.5, margin=\"0.2,0.12\", label=\"Hash Hoja (hash(Data))\\n%2\"];\n")
                   .arg(idActual).arg(hashCorto);

        // Bloque de Datos (Data Block) debajo de la hoja (como en visuales/7.png)
        int idData = contador++;
        QString codTx = QString::fromStdString(nodo->transaccion.codigo_transaccion);
        QString cliente = QString::fromStdString(nodo->transaccion.id_cliente);
        QString funcion = QString::fromStdString(nodo->transaccion.codigo_funcion);
        int f = nodo->transaccion.fila;
        int c = nodo->transaccion.columna;
        double m = nodo->transaccion.monto;

        dot += QString("    d%1 [shape=box, style=\"filled\", fillcolor=\"#FFE6CC\", color=\"#D79B00\", penwidth=1.2, margin=\"0.15,0.1\", label=\"Data Block (Transacción)\\nTx: %2 | Cliente: %3\\nFunción: %4 | Asiento: [%5,%6]\\nMonto: Q%7\"];\n")
                   .arg(idData).arg(codTx).arg(cliente).arg(funcion).arg(f).arg(c).arg(m, 0, 'f', 2);
        dot += QString("    n%1 -> d%2 [style=dashed, color=\"#B26B00\", label=\" data\"];\n").arg(idActual).arg(idData);
    } else {
        dot += QString("    n%1 [shape=box, style=\"filled,rounded\", fillcolor=\"#DAE8FC\", color=\"#6C8EBF\", penwidth=1.2, margin=\"0.2,0.12\", label=\"Hash Intermedio (hash(Izq+Der))\\n%2\"];\n")
                   .arg(idActual).arg(hashCorto);
    }

    if (nodo->izquierda) {
        int idIzq = contador;
        generarDotRecursivo(nodo->izquierda, dot, contador);
        dot += QString("    n%1 -> n%2 [color=\"#555555\", penwidth=1.3];\n").arg(idActual).arg(idIzq);
    }
    if (nodo->derecha) {
        int idDer = contador;
        generarDotRecursivo(nodo->derecha, dot, contador);
        dot += QString("    n%1 -> n%2 [color=\"#555555\", penwidth=1.3];\n").arg(idActual).arg(idDer);
    }
}

QString ArbolMerkle::generarDot() const {
    QString dot = "digraph ArbolMerkle {\n";
    dot += "    rankdir=TB;\n";
    dot += "    bgcolor=\"white\";\n";
    dot += "    node [fontname=\"Segoe UI\", fontsize=10];\n";
    dot += "    edge [fontname=\"Segoe UI\", fontsize=9];\n";

    if (!raiz) {
        dot += "    vacio [shape=box, label=\"Árbol de Merkle Vacío\"];\n";
        dot += "}\n";
        return dot;
    }

    int contador = 0;
    generarDotRecursivo(raiz, dot, contador);
    dot += "}\n";
    return dot;
}
