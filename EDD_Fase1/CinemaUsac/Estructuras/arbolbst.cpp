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