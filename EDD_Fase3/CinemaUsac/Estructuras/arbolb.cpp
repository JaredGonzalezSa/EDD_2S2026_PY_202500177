#include "arbolb.h"
#include <iomanip>
#include <sstream>

ArbolB::ArbolB() {
    raiz = nullptr;
    maxIdGenerado = 0; // Inicializamos
}

// =================== INSERCIÓN Y SPLIT ===================
void ArbolB::insertar(Cliente k) {
    // NUEVO: Extraemos el numérico para evitar fallas futuras
    try {
        // Solo consideramos IDs cortos generados por el sistema, ignoramos los DPIs gigantes
        if (k.id.length() <= 8) { 
            long long num = stoll(k.id);
            if (num > 0 && num > maxIdGenerado) {
                maxIdGenerado = num;
            }
        }
    } catch (...) {}

    // Si el árbol está vacío
    if (raiz == nullptr) {
        raiz = new NodoB(true);
        raiz->claves[0] = k;
        raiz->n = 1;
    } else {
        // Si la raíz está llena (tiene 3 claves), el árbol debe crecer en altura
        if (raiz->n == 3) {
            NodoB* s = new NodoB(false); // Nueva raíz
            s->hijos[0] = raiz;          // La raíz antigua se vuelve el primer hijo
            dividirHijo(0, raiz, s);     // Partimos la raíz antigua

            // Decidimos a cuál de los dos nuevos hijos va la nueva clave
            int i = 0;
            if (s->claves[0].id < k.id) {
                i++;
            }
            insertarNoLleno(s->hijos[i], k);

            raiz = s; // Asignamos la nueva raíz
        } else {
            insertarNoLleno(raiz, k);
        }
    }
}

void ArbolB::insertarNoLleno(NodoB* x, Cliente k) {
    int i = x->n - 1;

    if (x->hoja) {
        // Encontrar la ubicación e insertar ordenadamente en el arreglo
        while (i >= 0 && x->claves[i].id > k.id) {
            x->claves[i + 1] = x->claves[i];
            i--;
        }
        x->claves[i + 1] = k;
        x->n = x->n + 1;
    } else {
        // Buscar el hijo adecuado
        while (i >= 0 && x->claves[i].id > k.id) {
            i--;
        }
        i++;

        // Si el hijo está lleno, lo dividimos (Split)
        if (x->hijos[i]->n == 3) {
            dividirHijo(i, x->hijos[i], x);
            // Tras dividir, la clave central sube a x. Decidimos qué mitad tomar.
            if (x->claves[i].id < k.id) {
                i++;
            }
        }
        insertarNoLleno(x->hijos[i], k);
    }
}

void ArbolB::dividirHijo(int i, NodoB* y, NodoB* x) {
    NodoB* z = new NodoB(y->hoja);
    z->n = 1; // z se quedará con 1 clave (la derecha)

    // Pasamos la clave 2 de 'y' a la posición 0 de 'z'
    z->claves[0] = y->claves[2];

    // Si no es hoja, pasamos los 2 últimos hijos de 'y' a 'z'
    if (!y->hoja) {
        z->hijos[0] = y->hijos[2];
        z->hijos[1] = y->hijos[3];
    }

    y->n = 1; // 'y' se reduce a 1 clave (la izquierda)

    // Movemos los hijos del padre (x) para hacer espacio para 'z'
    for (int j = x->n; j >= i + 1; j--) {
        x->hijos[j + 1] = x->hijos[j];
    }
    x->hijos[i + 1] = z;

    // Movemos las claves del padre para hacer espacio para la clave central de 'y'
    for (int j = x->n - 1; j >= i; j--) {
        x->claves[j + 1] = x->claves[j];
    }
    x->claves[i] = y->claves[1]; // Subimos la clave central (índice 1)
    x->n = x->n + 1;
}

// =================== BÚSQUEDA ===================
Cliente* ArbolB::buscarRecursivo(NodoB* nodo, string id) {
    if (nodo == nullptr) return nullptr;

    int i = 0;
    while (i < nodo->n && id > nodo->claves[i].id) {
        i++;
    }

    if (i < nodo->n && id == nodo->claves[i].id) {
        return &(nodo->claves[i]); // Retornamos el puntero en memoria de este cliente
    }

    if (nodo->hoja) {
        return nullptr; // Llegamos al final y no estaba
    }

    return buscarRecursivo(nodo->hijos[i], id);
}

Cliente* ArbolB::buscar(string id) {
    return buscarRecursivo(raiz, id);
}

Cliente* ArbolB::buscarPorCorreo(string correo) {
    return buscarPorCorreoRecursivo(raiz, correo);
}

Cliente* ArbolB::buscarPorCorreoRecursivo(NodoB* nodo, string correo) {
    if (nodo == nullptr) return nullptr;

    // Revisamos las claves del nodo actual
    for (int i = 0; i < nodo->n; i++) {
        if (nodo->claves[i].correo == correo) {
            return &(nodo->claves[i]);
        }
    }

    // Si no es hoja, buscamos recursivamente en los hijos
    if (!nodo->hoja) {
        for (int i = 0; i <= nodo->n; i++) {
            Cliente* encontrado = buscarPorCorreoRecursivo(nodo->hijos[i], correo);
            if (encontrado != nullptr) return encontrado;
        }
    }
    return nullptr;
}
// =================== AUTO GENERACIÓN DE ID ===================
string ArbolB::obtenerSiguienteID() {
    maxIdGenerado++; // Aumentamos nuestro contador global, libre de fallos
    
    stringstream ss;
    ss << setw(4) << setfill('0') << maxIdGenerado;
    return ss.str();
}

#include "tablahash.h" // Incluimos TablaHash aquí para evitar dependencias circulares

void ArbolB::obtenerTodosLosClientes(NodoB* nodo, QJsonArray& arreglo, TablaHash* hash) {
    if (nodo == nullptr) return;
    int i;
    for (i = 0; i < nodo->n; i++) {
        if (!nodo->hoja) {
            obtenerTodosLosClientes(nodo->hijos[i], arreglo, hash);
        }
        
        QJsonObject objCliente;
        objCliente["id"] = QString::fromStdString(nodo->claves[i].id);
        objCliente["nombre"] = QString::fromStdString(nodo->claves[i].nombre);
        objCliente["correo"] = QString::fromStdString(nodo->claves[i].correo);
        objCliente["telefono"] = QString::fromStdString(nodo->claves[i].telefono);
        objCliente["password"] = QString::fromStdString(nodo->claves[i].password);
        objCliente["tipo"] = QString::fromStdString(nodo->claves[i].tipo);

        // Agregamos sus reservas leyendo desde la TablaHash
        QJsonArray arregloReservas;
        for (int rIndex = 0; rIndex < nodo->claves[i].cantidad_reservas; rIndex++) {
            string cod_res = nodo->claves[i].codigos_reservas[rIndex];
            Reserva* res = hash->buscar(cod_res);
            if (res != nullptr) {
                QJsonObject objRes;
                objRes["codigo_reserva"] = QString::fromStdString(res->codigo_reserva);
                objRes["codigo_funcion"] = QString::fromStdString(res->codigo_funcion);
                objRes["fila"] = res->fila;
                objRes["columna"] = res->columna;
                objRes["fecha_reserva"] = QString::fromStdString(res->fecha_reserva);
                arregloReservas.append(objRes);
            }
        }
        objCliente["reservas"] = arregloReservas;
        
        arreglo.append(objCliente);
    }
    if (!nodo->hoja) {
        obtenerTodosLosClientes(nodo->hijos[i], arreglo, hash);
    }
}