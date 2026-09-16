#include "arbolb.h"

ArbolB::ArbolB() {
    raiz = nullptr;
}

// =================== INSERCIÓN Y SPLIT ===================
void ArbolB::insertar(Cliente k) {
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