#include "arbolbst.h"

// Constructor
ArbolBST::ArbolBST() {
    raiz = nullptr;
}

// Método público para insertar
void ArbolBST::insertar(Pelicula p) {
    raiz = insertarRecursivo(raiz, p);
}

// Lógica de inserción del BST (Ordenado por Código de Película)
NodoBST* ArbolBST::insertarRecursivo(NodoBST* nodo, Pelicula p) {
    // Si el nodo está vacío, insertamos aquí
    if (nodo == nullptr) {
        return new NodoBST(p);
    }

    // Si el código es menor, va a la izquierda
    if (p.codigo < nodo->pelicula.codigo) {
        nodo->izquierdo = insertarRecursivo(nodo->izquierdo, p);
    }
    // Si el código es mayor, va a la derecha
    else if (p.codigo > nodo->pelicula.codigo) {
        nodo->derecho = insertarRecursivo(nodo->derecho, p);
    }
    // (Si es igual, no lo insertamos para evitar duplicados)

    return nodo;
}

// Método público para imprimir la cartelera
void ArbolBST::mostrarInorden() {
    inordenRecursivo(raiz);
}

// Recorrido Inorden: Izquierda -> Raíz -> Derecha
void ArbolBST::inordenRecursivo(NodoBST* nodo) {
    if (nodo != nullptr) {
        inordenRecursivo(nodo->izquierdo);
        cout << "Codigo: " << nodo->pelicula.codigo << " | Titulo: " << nodo->pelicula.titulo << endl;
        inordenRecursivo(nodo->derecho);
    }
}

// Lógica de Carga Masiva (Lectura de Archivos)
void ArbolBST::cargarDesdeCSV(string ruta) {
    ifstream archivo(ruta);
    string linea;

    if (!archivo.is_open()) {
        cout << "Error: No se pudo abrir el archivo CSV en la ruta: " << ruta << endl;
        return;
    }

    // Leer la primera línea (los encabezados) y descartarla
    getline(archivo, linea);

    // Leer el resto del archivo línea por línea
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string cod, tit, gen, dur_str, clasif, idio, f_estreno, f_fin;

        // Separar por comas
        getline(ss, cod, ',');
        getline(ss, tit, ',');
        getline(ss, gen, ',');
        getline(ss, dur_str, ',');
        getline(ss, clasif, ',');
        getline(ss, idio, ',');
        getline(ss, f_estreno, ',');
        getline(ss, f_fin, ',');

        // Convertir la duración de string a entero
        int dur = 0;
        if (!dur_str.empty()) {
            dur = stoi(dur_str); // Función nativa de C++ para parsear int
        }

        // Crear el objeto y meterlo al árbol
        Pelicula nuevaPelicula(cod, tit, gen, dur, clasif, idio, f_estreno, f_fin);
        insertar(nuevaPelicula);
    }

    archivo.close();
    cout << "Exito: Carga masiva completada correctamente." << endl;
}


// ==========================================================
// ELIMINACIÓN EN EL ÁRBOL BST
// ==========================================================

void ArbolBST::eliminar(string codigo) {
    raiz = eliminarRecursivo(raiz, codigo);
}

NodoBST* ArbolBST::encontrarMinimo(NodoBST* nodo) {
    NodoBST* actual = nodo;
    while (actual && actual->izquierdo != nullptr) {
        actual = actual->izquierdo;
    }
    return actual;
}

NodoBST* ArbolBST::eliminarRecursivo(NodoBST* nodo, string codigo) {
    if (nodo == nullptr) return nodo;

    // Buscar el nodo
    if (codigo < nodo->pelicula.codigo) {
        nodo->izquierdo = eliminarRecursivo(nodo->izquierdo, codigo);
    } else if (codigo > nodo->pelicula.codigo) {
        nodo->derecho = eliminarRecursivo(nodo->derecho, codigo);
    } else {
        // Nodo encontrado. Caso 1: Sin hijos o un solo hijo
        if (nodo->izquierdo == nullptr) {
            NodoBST* temp = nodo->derecho;
            delete nodo;
            return temp;
        } else if (nodo->derecho == nullptr) {
            NodoBST* temp = nodo->izquierdo;
            delete nodo;
            return temp;
        }
        // Caso 2: Dos hijos. Obtener el sucesor inorden (el menor del subárbol derecho)
        NodoBST* temp = encontrarMinimo(nodo->derecho);
        nodo->pelicula = temp->pelicula; // Copiar los datos del sucesor
        nodo->derecho = eliminarRecursivo(nodo->derecho, temp->pelicula.codigo); // Eliminar el sucesor
    }
    return nodo;
}
// ================= BÚSQUEDA =================
NodoBST* ArbolBST::buscar(string codigo) {
    return buscarRecursivo(raiz, codigo);
}

NodoBST* ArbolBST::buscarRecursivo(NodoBST* nodo, string codigo) {
    if (nodo == nullptr || nodo->pelicula.codigo == codigo)
        return nodo;

    if (codigo < nodo->pelicula.codigo)
        return buscarRecursivo(nodo->izquierdo, codigo);
    else
        return buscarRecursivo(nodo->derecho, codigo);
}

// ================= BÚSQUEDA POR NOMBRE =================
#include <QString>

NodoBST* ArbolBST::buscarPorNombre(string nombre) {
    return buscarPorNombreRecursivo(raiz, nombre);
}

NodoBST* ArbolBST::buscarPorNombreRecursivo(NodoBST* nodo, string nombre) {
    if (nodo == nullptr) return nullptr;

    QString tituloAct = QString::fromStdString(nodo->pelicula.titulo);
    QString busqueda = QString::fromStdString(nombre);

    if (tituloAct.contains(busqueda, Qt::CaseInsensitive)) {
        return nodo; // Lo encontró
    }

    // Como el BST está ordenado por ID, para buscar por nombre debemos recorrer TODO el árbol
    NodoBST* izq = buscarPorNombreRecursivo(nodo->izquierdo, nombre);
    if (izq != nullptr) return izq;

    return buscarPorNombreRecursivo(nodo->derecho, nombre);
}