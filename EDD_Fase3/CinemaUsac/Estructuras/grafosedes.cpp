#include "grafosedes.h"
#include <sstream>
#include <algorithm>

GrafoSedes::GrafoSedes() {
    cabeza = nullptr;
    cantidadSedes = 0;
}

GrafoSedes::~GrafoSedes() {
    NodoSede* actSede = cabeza;
    while (actSede != nullptr) {
        eliminarAristasDeSede(actSede);
        NodoSede* aux = actSede;
        actSede = actSede->siguiente;
        delete aux;
    }
    cabeza = nullptr;
    cantidadSedes = 0;
}

void GrafoSedes::eliminarAristasDeSede(NodoSede* nodo) {
    if (nodo == nullptr) return;
    NodoArista* actArista = nodo->listaAristas;
    while (actArista != nullptr) {
        NodoArista* aux = actArista;
        actArista = actArista->siguiente;
        delete aux;
    }
    nodo->listaAristas = nullptr;
}

bool GrafoSedes::existeSede(string codigo) {
    return buscarSede(codigo) != nullptr;
}

NodoSede* GrafoSedes::buscarSede(string codigo) {
    NodoSede* act = cabeza;
    while (act != nullptr) {
        if (act->sede.codigo == codigo) {
            return act;
        }
        act = act->siguiente;
    }
    return nullptr;
}

bool GrafoSedes::insertarSede(Sede s) {
    if (existeSede(s.codigo)) {
        return false; // Rechazar si ya existe según regla de negocio
    }

    NodoSede* nuevo = new NodoSede(s);
    if (cabeza == nullptr) {
        cabeza = nuevo;
    } else {
        NodoSede* act = cabeza;
        while (act->siguiente != nullptr) {
            act = act->siguiente;
        }
        act->siguiente = nuevo;
    }
    cantidadSedes++;
    return true;
}

bool GrafoSedes::editarSede(string codigo, string nuevoNombre, string nuevaDir, int nuevasSalas, string nuevoTel) {
    NodoSede* nodo = buscarSede(codigo);
    if (nodo == nullptr) return false;

    nodo->sede.nombre = nuevoNombre;
    nodo->sede.direccion = nuevaDir;
    nodo->sede.cantidad_salas = nuevasSalas;
    nodo->sede.telefono = nuevoTel;
    return true;
}

bool GrafoSedes::eliminarSede(string codigo) {
    NodoSede* act = cabeza;
    NodoSede* ant = nullptr;

    while (act != nullptr && act->sede.codigo != codigo) {
        ant = act;
        act = act->siguiente;
    }

    if (act == nullptr) return false; // No encontrada

    // 1. Eliminar aristas incidentes en todas las demás sedes que apunten a esta sede
    NodoSede* it = cabeza;
    while (it != nullptr) {
        if (it != act) {
            eliminarArista(it->sede.codigo, codigo);
        }
        it = it->siguiente;
    }

    // 2. Liberar la lista de aristas de la propia sede
    eliminarAristasDeSede(act);

    // 3. Desvincular de la lista de vértices
    if (ant == nullptr) {
        cabeza = act->siguiente;
    } else {
        ant->siguiente = act->siguiente;
    }

    delete act;
    cantidadSedes--;
    return true;
}

void GrafoSedes::agregarOActualizarArista(string origen, string destino, int peso) {
    NodoSede* nodoOrigen = buscarSede(origen);
    NodoSede* nodoDestino = buscarSede(destino);
    if (nodoOrigen == nullptr || nodoDestino == nullptr || origen == destino) return;

    // Actualizar o agregar de Origen -> Destino
    NodoArista* arista = nodoOrigen->listaAristas;
    bool encontrada = false;
    while (arista != nullptr) {
        if (arista->codigoDestino == destino) {
            arista->peso = peso;
            encontrada = true;
            break;
        }
        arista = arista->siguiente;
    }
    if (!encontrada) {
        NodoArista* nueva = new NodoArista(destino, peso);
        nueva->siguiente = nodoOrigen->listaAristas;
        nodoOrigen->listaAristas = nueva;
    }

    // Actualizar o agregar de Destino -> Origen (Grafo No Dirigido)
    arista = nodoDestino->listaAristas;
    encontrada = false;
    while (arista != nullptr) {
        if (arista->codigoDestino == origen) {
            arista->peso = peso;
            encontrada = true;
            break;
        }
        arista = arista->siguiente;
    }
    if (!encontrada) {
        NodoArista* nueva = new NodoArista(origen, peso);
        nueva->siguiente = nodoDestino->listaAristas;
        nodoDestino->listaAristas = nueva;
    }
}

void GrafoSedes::eliminarArista(string origen, string destino) {
    NodoSede* nodoOrigen = buscarSede(origen);
    if (nodoOrigen != nullptr) {
        NodoArista* act = nodoOrigen->listaAristas;
        NodoArista* ant = nullptr;
        while (act != nullptr) {
            if (act->codigoDestino == destino) {
                if (ant == nullptr) nodoOrigen->listaAristas = act->siguiente;
                else ant->siguiente = act->siguiente;
                delete act;
                break;
            }
            ant = act;
            act = act->siguiente;
        }
    }

    NodoSede* nodoDestino = buscarSede(destino);
    if (nodoDestino != nullptr) {
        NodoArista* act = nodoDestino->listaAristas;
        NodoArista* ant = nullptr;
        while (act != nullptr) {
            if (act->codigoDestino == origen) {
                if (ant == nullptr) nodoDestino->listaAristas = act->siguiente;
                else ant->siguiente = act->siguiente;
                delete act;
                break;
            }
            ant = act;
            act = act->siguiente;
        }
    }
}

void GrafoSedes::limpiarTodasLasAristas() {
    NodoSede* act = cabeza;
    while (act != nullptr) {
        eliminarAristasDeSede(act);
        act = act->siguiente;
    }
}

// Helper recursivo para extraer películas por sede desde el Árbol AVL
static void extraerPeliculasDeSede(NodoAVL* nodo, const string& codSede, QStringList& listaPelis) {
    if (nodo == nullptr) return;
    extraerPeliculasDeSede(nodo->izquierdo, codSede, listaPelis);
    if (nodo->funcion.sede == codSede) {
        QString codPeli = QString::fromStdString(nodo->funcion.pelicula);
        if (!listaPelis.contains(codPeli)) {
            listaPelis.append(codPeli);
        }
    }
    extraerPeliculasDeSede(nodo->derecho, codSede, listaPelis);
}

void GrafoSedes::recalcularAristas(ArbolAVL* arbolFunciones) {
    limpiarTodasLasAristas();
    if (arbolFunciones == nullptr || cantidadSedes < 2) return;

    // Comparar cada par único de sedes (i < j)
    NodoSede* sedeA = cabeza;
    while (sedeA != nullptr) {
        QStringList pelisA;
        extraerPeliculasDeSede(arbolFunciones->raiz, sedeA->sede.codigo, pelisA);

        NodoSede* sedeB = sedeA->siguiente;
        while (sedeB != nullptr) {
            QStringList pelisB;
            extraerPeliculasDeSede(arbolFunciones->raiz, sedeB->sede.codigo, pelisB);

            // Calcular intersección (películas en común)
            int enComun = 0;
            for (const QString& pA : pelisA) {
                if (pelisB.contains(pA)) {
                    enComun++;
                }
            }

            if (enComun > 0) {
                agregarOActualizarArista(sedeA->sede.codigo, sedeB->sede.codigo, enComun);
            }

            sedeB = sedeB->siguiente;
        }
        sedeA = sedeA->siguiente;
    }
}

// Búsqueda de camino más corto en saltos (BFS)
string GrafoSedes::buscarCaminoMasCortoBFS(string origen, string destino, int& saltos) {
    saltos = -1;
    if (!existeSede(origen) || !existeSede(destino)) {
        return "Una o ambas sedes no existen en el sistema.";
    }
    if (origen == destino) {
        saltos = 0;
        return origen + " (Misma sede, 0 saltos)";
    }

    // Estructuras para BFS sin contenedores complejos
    QList<string> cola;
    QList<string> visitados;
    QList<pair<string, string>> padres; // <hijo, padre>

    cola.append(origen);
    visitados.append(origen);

    bool encontrado = false;
    while (!cola.isEmpty()) {
        string actual = cola.takeFirst();
        if (actual == destino) {
            encontrado = true;
            break;
        }

        NodoSede* nodoAct = buscarSede(actual);
        if (nodoAct != nullptr) {
            NodoArista* arista = nodoAct->listaAristas;
            while (arista != nullptr) {
                if (!visitados.contains(arista->codigoDestino)) {
                    visitados.append(arista->codigoDestino);
                    padres.append({arista->codigoDestino, actual});
                    cola.append(arista->codigoDestino);
                }
                arista = arista->siguiente;
            }
        }
    }

    if (!encontrado) {
        return "No existe ruta o conexión compartida entre " + origen + " y " + destino + ".";
    }

    // Reconstruir la ruta hacia atrás
    QList<string> ruta;
    string cur = destino;
    ruta.prepend(cur);

    while (cur != origen) {
        for (const auto& p : padres) {
            if (p.first == cur) {
                cur = p.second;
                ruta.prepend(cur);
                break;
            }
        }
    }

    saltos = ruta.size() - 1;
    string resultado = "";
    for (int i = 0; i < ruta.size(); i++) {
        resultado += ruta[i];
        if (i < ruta.size() - 1) resultado += " -> ";
    }
    resultado += " (" + to_string(saltos) + " salto" + (saltos == 1 ? "" : "s") + ")";
    return resultado;
}

struct AristaRanking {
    string origen;
    string destino;
    int peso;
};

QStringList GrafoSedes::obtenerRankingAristas() {
    QList<AristaRanking> lista;
    NodoSede* actSede = cabeza;

    while (actSede != nullptr) {
        NodoArista* arista = actSede->listaAristas;
        while (arista != nullptr) {
            if (actSede->sede.codigo < arista->codigoDestino) {
                lista.append({actSede->sede.codigo, arista->codigoDestino, arista->peso});
            }
            arista = arista->siguiente;
        }
        actSede = actSede->siguiente;
    }

    // Ordenar de mayor a menor peso
    sort(lista.begin(), lista.end(), [](const AristaRanking& a, const AristaRanking& b) {
        return a.peso > b.peso;
    });

    QStringList resultado;
    for (const auto& r : lista) {
        NodoSede* s1 = buscarSede(r.origen);
        NodoSede* s2 = buscarSede(r.destino);
        QString nom1 = s1 ? QString::fromStdString(s1->sede.nombre) : "";
        QString nom2 = s2 ? QString::fromStdString(s2->sede.nombre) : "";

        QString linea = QString::fromStdString(r.origen) + " (" + nom1 + ") <---> " +
                        QString::fromStdString(r.destino) + " (" + nom2 + ")  |  Películas en común: " +
                        QString::number(r.peso);
        resultado.append(linea);
    }
    return resultado;
}

QStringList GrafoSedes::obtenerSedesSimilares(string codigoSede) {
    QStringList resultado;
    NodoSede* nodo = buscarSede(codigoSede);
    if (nodo == nullptr) return resultado;

    QList<pair<string, int>> vecinos;
    NodoArista* arista = nodo->listaAristas;
    while (arista != nullptr) {
        vecinos.append({arista->codigoDestino, arista->peso});
        arista = arista->siguiente;
    }

    // Ordenar descendente por peso
    sort(vecinos.begin(), vecinos.end(), [](const pair<string, int>& a, const pair<string, int>& b) {
        return a.second > b.second;
    });

    for (const auto& v : vecinos) {
        NodoSede* s = buscarSede(v.first);
        QString nom = s ? QString::fromStdString(s->sede.nombre) : "";
        resultado.append(QString::fromStdString(v.first) + " - " + nom + " (" + QString::number(v.second) + " películas compartidas)");
    }
    return resultado;
}

string GrafoSedes::generarDotGrafo() {
    stringstream ss;
    ss << "graph G {\n";
    ss << "    layout=neato;\n";
    ss << "    overlap=false;\n";
    ss << "    splines=true;\n";
    ss << "    node [shape=circle, style=filled, fillcolor=\"#a6d8f0\", fontname=\"Arial\", fontsize=9, width=1.9, fixedsize=true];\n";
    ss << "    edge [color=\"#333333\", fontname=\"Arial\", fontsize=10, penwidth=1.3];\n\n";

    // Vértices (Nodos de Sedes)
    NodoSede* actSede = cabeza;
    while (actSede != nullptr) {
        ss << "    " << actSede->sede.codigo << " [label=\""
           << actSede->sede.codigo << "\\n"
           << actSede->sede.nombre << "\\n"
           << actSede->sede.direccion << "\\n"
           << "Salas: " << actSede->sede.cantidad_salas << "\\n"
           << "Tel: " << actSede->sede.telefono << "\"];\n";
        actSede = actSede->siguiente;
    }

    ss << "\n";

    // Aristas (Solo se imprimen una vez para no duplicar en grafo no dirigido)
    actSede = cabeza;
    while (actSede != nullptr) {
        NodoArista* arista = actSede->listaAristas;
        while (arista != nullptr) {
            if (actSede->sede.codigo < arista->codigoDestino) {
                ss << "    " << actSede->sede.codigo << " -- " << arista->codigoDestino
                   << " [label=\" " << arista->peso << " \", fontcolor=\"#b71c1c\"];\n";
            }
            arista = arista->siguiente;
        }
        actSede = actSede->siguiente;
    }

    ss << "}\n";
    return ss.str();
}

string GrafoSedes::generarDotListaAdyacencia() {
    stringstream ss;
    ss << "digraph ListaAdyacencia {\n";
    ss << "    rankdir=LR;\n";
    ss << "    node [fontname=\"Arial\", fontsize=10];\n";
    ss << "    edge [color=\"#555555\", arrowhead=vee];\n\n";

    if (cabeza == nullptr) {
        ss << "    vacio [label=\"Grafo vacío\", shape=none];\n";
        ss << "}\n";
        return ss.str();
    }

    // Cabeceras de sedes
    NodoSede* actSede = cabeza;
    int idxSede = 0;
    while (actSede != nullptr) {
        string headerId = "sede_" + actSede->sede.codigo;
        ss << "    " << headerId << " [shape=box, style=filled, fillcolor=\"#bbdefb\", label=\"Sede: "
           << actSede->sede.codigo << " | " << actSede->sede.nombre << "\"];\n";

        NodoArista* arista = actSede->listaAristas;
        string ultimoId = headerId;
        int idxArista = 0;
        while (arista != nullptr) {
            string aristaId = "arista_" + actSede->sede.codigo + "_" + to_string(idxArista);
            ss << "    " << aristaId << " [shape=ellipse, style=filled, fillcolor=\"#fff9c4\", label=\""
               << arista->codigoDestino << " (Peso: " << arista->peso << ")\"];\n";
            ss << "    " << ultimoId << " -> " << aristaId << ";\n";
            ultimoId = aristaId;
            idxArista++;
            arista = arista->siguiente;
        }

        // Puntero null al final de la lista
        string nullId = "null_" + actSede->sede.codigo;
        ss << "    " << nullId << " [shape=plaintext, label=\"NULL\"];\n";
        ss << "    " << ultimoId << " -> " << nullId << ";\n\n";

        actSede = actSede->siguiente;
        idxSede++;
    }

    ss << "}\n";
    return ss.str();
}

void GrafoSedes::obtenerTodasLasSedes(QList<Sede>& lista) {
    lista.clear();
    NodoSede* act = cabeza;
    while (act != nullptr) {
        lista.append(act->sede);
        act = act->siguiente;
    }
}

int GrafoSedes::getCantidadSedes() {
    return cantidadSedes;
}

NodoSede* GrafoSedes::getCabeza() {
    return cabeza;
}
