#include "arbolavl.h"

ArbolAVL::ArbolAVL() {
    raiz = nullptr;
}

// ================= FUNCIONES UTILITARIAS =================
int ArbolAVL::altura(NodoAVL* N) {
    if (N == nullptr) return 0;
    return N->altura;
}

int ArbolAVL::maximo(int a, int b) {
    return (a > b) ? a : b;
}

int ArbolAVL::obtenerBalance(NodoAVL* N) {
    if (N == nullptr) return 0;
    return altura(N->izquierdo) - altura(N->derecho);
}

// ================= ROTACIONES =================
NodoAVL* ArbolAVL::rotacionDerecha(NodoAVL* y) {
    NodoAVL* x = y->izquierdo;
    NodoAVL* T2 = x->derecho;

    // Realizar rotación
    x->derecho = y;
    y->izquierdo = T2;

    // Actualizar alturas
    y->altura = maximo(altura(y->izquierdo), altura(y->derecho)) + 1;
    x->altura = maximo(altura(x->izquierdo), altura(x->derecho)) + 1;

    return x; // Nueva raíz del subárbol
}

NodoAVL* ArbolAVL::rotacionIzquierda(NodoAVL* x) {
    NodoAVL* y = x->derecho;
    NodoAVL* T2 = y->izquierdo;

    // Realizar rotación
    y->izquierdo = x;
    x->derecho = T2;

    // Actualizar alturas
    x->altura = maximo(altura(x->izquierdo), altura(x->derecho)) + 1;
    y->altura = maximo(altura(y->izquierdo), altura(y->derecho)) + 1;

    return y; // Nueva raíz del subárbol
}

// ================= INSERCIÓN =================
void ArbolAVL::insertar(Funcion f) {
    raiz = insertarRecursivo(raiz, f);
}

NodoAVL* ArbolAVL::insertarRecursivo(NodoAVL* nodo, Funcion f) {
    // 1. Inserción normal de BST
    if (nodo == nullptr)
        return new NodoAVL(f);

    if (f.codigo_funcion < nodo->funcion.codigo_funcion)
        nodo->izquierdo = insertarRecursivo(nodo->izquierdo, f);
    else if (f.codigo_funcion > nodo->funcion.codigo_funcion)
        nodo->derecho = insertarRecursivo(nodo->derecho, f);
    else
        return nodo; // No se permiten códigos duplicados

    // 2. Actualizar altura del nodo ancestro
    nodo->altura = 1 + maximo(altura(nodo->izquierdo), altura(nodo->derecho));

    // 3. Obtener el factor de balanceo
    int balance = obtenerBalance(nodo);

    // 4. Si el nodo se desbalancea, probamos los 4 casos matemáticos

    // Caso Izquierda-Izquierda
    if (balance > 1 && f.codigo_funcion < nodo->izquierdo->funcion.codigo_funcion)
        return rotacionDerecha(nodo);

    // Caso Derecha-Derecha
    if (balance < -1 && f.codigo_funcion > nodo->derecho->funcion.codigo_funcion)
        return rotacionIzquierda(nodo);

    // Caso Izquierda-Derecha
    if (balance > 1 && f.codigo_funcion > nodo->izquierdo->funcion.codigo_funcion) {
        nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
        return rotacionDerecha(nodo);
    }

    // Caso Derecha-Izquierda
    if (balance < -1 && f.codigo_funcion < nodo->derecho->funcion.codigo_funcion) {
        nodo->derecho = rotacionDerecha(nodo->derecho);
        return rotacionIzquierda(nodo);
    }

    // Retorna el puntero del nodo (sin cambios de estructura)
    return nodo;
}

// ================= BÚSQUEDA =================
NodoAVL* ArbolAVL::buscar(string codigo_funcion) {
    NodoAVL* actual = raiz;
    while (actual != nullptr) {
        if (codigo_funcion < actual->funcion.codigo_funcion)
            actual = actual->izquierdo;
        else if (codigo_funcion > actual->funcion.codigo_funcion)
            actual = actual->derecho;
        else
            return actual; // Encontrado
    }
    return nullptr; // No existe
}

// (La eliminación la implementaremos en el próximo paso para no saturar de código)
// ================= ELIMINACIÓN =================
NodoAVL* ArbolAVL::encontrarMinimo(NodoAVL* nodo) {
    NodoAVL* actual = nodo;
    while (actual->izquierdo != nullptr)
        actual = actual->izquierdo;
    return actual;
}

void ArbolAVL::eliminar(string codigo_funcion) {
    raiz = eliminarRecursivo(raiz, codigo_funcion);
}

NodoAVL* ArbolAVL::eliminarRecursivo(NodoAVL* nodo, string codigo_funcion) {
    if (nodo == nullptr) return nodo;

    if (codigo_funcion < nodo->funcion.codigo_funcion) {
        nodo->izquierdo = eliminarRecursivo(nodo->izquierdo, codigo_funcion);
    } else if (codigo_funcion > nodo->funcion.codigo_funcion) {
        nodo->derecho = eliminarRecursivo(nodo->derecho, codigo_funcion);
    } else {
        // Nodo con un solo hijo o sin hijos
        if ((nodo->izquierdo == nullptr) || (nodo->derecho == nullptr)) {
            NodoAVL* temp = nodo->izquierdo ? nodo->izquierdo : nodo->derecho;
            if (temp == nullptr) {
                temp = nodo;
                nodo = nullptr;
            } else {
                *nodo = *temp;
            }
            delete temp;
        } else {
            // Nodo con dos hijos: Obtener el sucesor inorden
            NodoAVL* temp = encontrarMinimo(nodo->derecho);
            nodo->funcion = temp->funcion;
            nodo->derecho = eliminarRecursivo(nodo->derecho, temp->funcion.codigo_funcion);
        }
    }

    if (nodo == nullptr) return nodo;

    // Actualizamos altura
    nodo->altura = 1 + maximo(altura(nodo->izquierdo), altura(nodo->derecho));

    // Balanceamos
    int balance = obtenerBalance(nodo);

    // Izquierda Izquierda
    if (balance > 1 && obtenerBalance(nodo->izquierdo) >= 0)
        return rotacionDerecha(nodo);
    // Izquierda Derecha
    if (balance > 1 && obtenerBalance(nodo->izquierdo) < 0) {
        nodo->izquierdo = rotacionIzquierda(nodo->izquierdo);
        return rotacionDerecha(nodo);
    }
    // Derecha Derecha
    if (balance < -1 && obtenerBalance(nodo->derecho) <= 0)
        return rotacionIzquierda(nodo);
    // Derecha Izquierda
    if (balance < -1 && obtenerBalance(nodo->derecho) > 0) {
        nodo->derecho = rotacionDerecha(nodo->derecho);
        return rotacionIzquierda(nodo);
    }

    return nodo;
}

// === Funciones por Película ===
void ArbolAVL::obtenerFuncionesPorPelicula(string codPeli, QStringList& lista) {
    obtenerFuncionesPorPeliculaRecursivo(raiz, codPeli, lista);
}

void ArbolAVL::obtenerFuncionesPorPeliculaRecursivo(NodoAVL* nodo, string codPeli, QStringList& lista) {
    if (nodo != nullptr) {
        obtenerFuncionesPorPeliculaRecursivo(nodo->izquierdo, codPeli, lista);
        if (nodo->funcion.pelicula == codPeli) {
            QString item = QString::fromStdString(nodo->funcion.codigo_funcion) + " - Sala " + 
                           QString::fromStdString(nodo->funcion.sala) + " - " + 
                           QString::fromStdString(nodo->funcion.horario);
            lista.append(item);
        }
        obtenerFuncionesPorPeliculaRecursivo(nodo->derecho, codPeli, lista);
    }
}

// ================= BÚSQUEDA DE TODAS LAS FUNCIONES =================
void ArbolAVL::obtenerTodasLasFunciones(QStringList& lista) {
    obtenerTodasLasFuncionesRecursivo(raiz, lista);
}

void ArbolAVL::obtenerTodasLasFuncionesRecursivo(NodoAVL* nodo, QStringList& lista) {
    if (nodo != nullptr) {
        obtenerTodasLasFuncionesRecursivo(nodo->izquierdo, lista);
        
        QString info = QString::fromStdString(nodo->funcion.codigo_funcion + " - Película: " + nodo->funcion.pelicula + " - " + nodo->funcion.horario + " - Sala " + nodo->funcion.sala);
        lista.append(info);
        
        obtenerTodasLasFuncionesRecursivo(nodo->derecho, lista);
    }
}

// === Funciones por Sede ===
void ArbolAVL::obtenerFuncionesPorSede(string codSede, QList<Funcion>& lista) {
    obtenerFuncionesPorSedeRecursivo(raiz, codSede, lista);
}

void ArbolAVL::obtenerFuncionesPorSedeRecursivo(NodoAVL* nodo, string codSede, QList<Funcion>& lista) {
    if (nodo != nullptr) {
        obtenerFuncionesPorSedeRecursivo(nodo->izquierdo, codSede, lista);
        if (nodo->funcion.sede == codSede) {
            lista.append(nodo->funcion);
        }
        obtenerFuncionesPorSedeRecursivo(nodo->derecho, codSede, lista);
    }
}

// === Sedes por Película ===
void ArbolAVL::obtenerSedesPorPelicula(string codPeli, QStringList& listaSedes) {
    obtenerSedesPorPeliculaRecursivo(raiz, codPeli, listaSedes);
}

void ArbolAVL::obtenerSedesPorPeliculaRecursivo(NodoAVL* nodo, string codPeli, QStringList& listaSedes) {
    if (nodo != nullptr) {
        obtenerSedesPorPeliculaRecursivo(nodo->izquierdo, codPeli, listaSedes);
        if (nodo->funcion.pelicula == codPeli && !nodo->funcion.sede.empty()) {
            QString s = QString::fromStdString(nodo->funcion.sede);
            if (!listaSedes.contains(s)) {
                listaSedes.append(s);
            }
        }
        obtenerSedesPorPeliculaRecursivo(nodo->derecho, codPeli, listaSedes);
    }
}

// === Funciones por Película y Sede ===
void ArbolAVL::obtenerFuncionesPorPeliculaYSede(string codPeli, string codSede, QList<Funcion>& lista) {
    obtenerFuncionesPorPeliculaYSedeRecursivo(raiz, codPeli, codSede, lista);
}

void ArbolAVL::obtenerFuncionesPorPeliculaYSedeRecursivo(NodoAVL* nodo, string codPeli, string codSede, QList<Funcion>& lista) {
    if (nodo != nullptr) {
        obtenerFuncionesPorPeliculaYSedeRecursivo(nodo->izquierdo, codPeli, codSede, lista);
        if (nodo->funcion.pelicula == codPeli && nodo->funcion.sede == codSede) {
            lista.append(nodo->funcion);
        }
        obtenerFuncionesPorPeliculaYSedeRecursivo(nodo->derecho, codPeli, codSede, lista);
    }
}