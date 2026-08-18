#include "listapromociones.h"

ListaPromociones::ListaPromociones() {
    primero = nullptr;
    ultimo = nullptr;
}

void ListaPromociones::insertar(Promocion p) {
    NodoPromocion* nuevo = new NodoPromocion(p);
    if (primero == nullptr) {
        primero = nuevo;
        ultimo = nuevo;
        primero->siguiente = primero; // Circular
    } else {
        ultimo->siguiente = nuevo;
        nuevo->siguiente = primero;   // Circular
        ultimo = nuevo;
    }
}

void ListaPromociones::agregarBeneficioAPromocion(string codPromo, Beneficio b) {
    if (primero == nullptr) return;

    NodoPromocion* actual = primero;
    do {
        if (actual->promocion.codigo == codPromo) {
            actual->promocion.beneficios->insertar(b);
            cout << "Beneficio agregado a la promocion " << codPromo << endl;
            return;
        }
        actual = actual->siguiente;
    } while (actual != primero);
}