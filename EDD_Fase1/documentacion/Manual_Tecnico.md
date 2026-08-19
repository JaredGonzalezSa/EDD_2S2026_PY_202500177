# Manual Técnico - Sistema CinemaUsac

**Curso:** Estructuras de Datos
**Proyecto:** EDD CinemaUsac - Fase 1
**Estudiante:** Carlos Alfonzo Jared González Sagastume
**Carné:** 202500177
**Fecha de Entrega:** 19 de agosto de 2026

---

## 1. Introducción al Sistema

**CinemaUsac** es un sistema informático de escritorio desarrollado para la gestión administrativa y atención en taquilla de un complejo de cines. El software está escrito en **C++17** y utiliza el framework **Qt 6** para el renderizado de la Interfaz Gráfica de Usuario (GUI).

La principal restricción arquitectónica del sistema es la **ausencia de colecciones predefinidas (STL)** (como `std::vector`, `std::list` o `std::map`). Toda la persistencia de datos, gestión de memoria dinámica (Heap) y recolección de basura se maneja nativamente a través de **Tipos de Datos Abstractos (TDAs)** desarrollados desde cero con punteros.

---

## 2. Estructura del Proyecto y Patrón Arquitectónico

El proyecto fue estructurado aplicando un patrón de diseño que separa claramente la interfaz de usuario, los modelos de datos y la lógica de las estructuras de memoria.

### 2.1 Árbol de Directorios

La base de código se divide en tres directorios principales:

```text
CinemaUsac/
├── Vistas/          # Lógica de la UI y controladores de eventos de Qt
│   ├── mainwindow.ui / .h / .cpp    (Enrutador principal)
│   ├── panellogin.ui / .h / .cpp    (Módulo de autenticación)
│   ├── paneladmin.ui / .h / .cpp    (Dashboard del administrador)
│   └── panelcliente.ui / .h / .cpp  (Dashboard de taquilla)
├── Modelos/         # Clases Plain Old Data (POD) - Estructuras base
│   ├── pelicula.h / .cpp
│   ├── promocion.h / .cpp
│   ├── beneficio.h / .cpp
│   └── solicitud.h / .cpp
└── Estructuras/     # Tipos de Datos Abstractos (TDAs) y Nodos
    ├── arbolbst.h / .cpp            (Cartelera)
    ├── matrizdispersa.h / .cpp      (Mapa de Asientos)
    ├── listapromociones.h / .cpp    (Lista Circular Jerárquica)
    └── listasolicitudes.h / .cpp    (Lista Circular Doble)
```

### 2.2 Gestión de Vistas (Enrutamiento)

El flujo de la aplicación es gestionado por la clase `MainWindow`. Para evitar abrir múltiples ventanas que saturen la memoria, se implementó un `QStackedWidget` que actúa como un "Router" de Vistas (Single Page Application approach).

* **`PanelLogin`** **(Índice 0):** Capta credenciales y emite una señal (`loginExitoso`) atrapada por `MainWindow` para hacer el cambio de índice.
* **`PanelAdmin`** **(Índice 1):** Instancia de manera global los punteros a los TDAs (`ArbolBST`, `MatrizDispersa`, etc.). Concentra la carga masiva y exportación de Graphviz.
* **`PanelCliente`** **(Índice 2):** Recibe por inyección de dependencias los punteros creados por el administrador mediante el método `setEstructuras(...)`, lo que permite que ambos paneles visualicen e interactúen con la misma memoria RAM en tiempo real.

### 2.3 Diagrama Arquitectónico

```mermaid
graph TD
    subgraph Capa de Presentacion Qt 6
        Login[PanelLogin: Autenticacion]
        Admin[PanelAdmin: Gestion Administrativa]
        Cliente[PanelCliente: Taquilla y Consultas]
    end

    subgraph Capa de Control y Enrutamiento
        Router[MainWindow: QStackedWidget Router]
    end

    subgraph Capa de Estructuras de Datos Memoria Dinamica
        BST[Arbol Binario de Busqueda - Cartelera]
        Matriz[Matriz Dispersa Ortogonal - Sala]
        LCL[Lista Circular de Listas - Promociones]
        LCDE[Lista Circular Doblemente Enlazada - Solicitudes]
    end

    subgraph Modulo de Renderizado
        DOT[Generador de Archivos DOT]
        GV[Graphviz Engine - dot.exe]
        PNG[Imagenes PNG con Timestamp]
    end

    Login --> Router
    Router --> Admin
    Router --> Cliente
    Admin <--> BST
    Admin <--> Matriz
    Admin <--> LCL
    Admin <--> LCDE
    Cliente <--> BST
    Cliente <--> Matriz
    Cliente <--> LCL
    Cliente <--> LCDE
    Admin --> DOT --> GV --> PNG
```

---

## 3. Tipos de Datos Abstractos (TDAs)

A continuación, se detalla el propósito, diseño y complejidad de las estructuras de datos fundamentales.

### 3.1 Árbol Binario de Búsqueda (BST) - Cartelera

**Propósito:** Almacenar el catálogo de películas optimizando la velocidad de búsqueda mediante código alfanumérico.

**Archivos implicados:** `nodobst.h`, `arbolbst.cpp`.

* **Diseño:** Cada `NodoBST` contiene un objeto `Pelicula` y dos punteros direccionales (`izquierdo`, `derecho`).
* **Complejidad:** `O(log n)` promedio para inserción, búsqueda y eliminación.
* **Visualización:** El catálogo se transfiere a las tablas de Qt (`QTableWidget`) mediante un recorrido **Inorden** (Subárbol Izquierdo → Raíz → Subárbol Derecho), asegurando que el cliente siempre vea el catálogo ordenado de `A-Z`.

#### Diagrama de Clases

```mermaid
classDiagram
    class NodoBST {
        +Pelicula pelicula
        +NodoBST* izquierdo
        +NodoBST* derecho
        +NodoBST(Pelicula p)
    }

    class ArbolBST {
        +NodoBST* raiz
        +insertar(Pelicula p)
        +eliminar(string codigo)
        +mostrarInorden()
        +cargarDesdeCSV(string ruta)
    }

    ArbolBST --> NodoBST : Compone
```

#### Algoritmo de Eliminación (Caso de 2 Hijos con Sucesor Inorden)

```cpp
NodoBST* ArbolBST::eliminarRecursivo(NodoBST* nodo, string codigo) {
    if (nodo == nullptr) return nodo;

    if (codigo < nodo->pelicula.codigo) {
        nodo->izquierdo = eliminarRecursivo(nodo->izquierdo, codigo);
    } else if (codigo > nodo->pelicula.codigo) {
        nodo->derecho = eliminarRecursivo(nodo->derecho, codigo);
    } else {
        // Casos con 0 o 1 hijo
        if (nodo->izquierdo == nullptr) {
            NodoBST* temp = nodo->derecho;
            delete nodo;
            return temp;
        } else if (nodo->derecho == nullptr) {
            NodoBST* temp = nodo->izquierdo;
            delete nodo;
            return temp;
        }

        // Caso con 2 hijos: Reemplazar con el mínimo del subárbol derecho
        NodoBST* temp = encontrarMinimo(nodo->derecho);
        nodo->pelicula = temp->pelicula;
        nodo->derecho = eliminarRecursivo(nodo->derecho, temp->pelicula.codigo);
    }

    return nodo;
}
```

### 3.2 Matriz Dispersa Ortogonal - Mapa de Asientos

**Propósito:** Representar los asientos de una sala de cine sin desperdiciar memoria en localidades vacías.

**Archivos implicados:** `nodomatriz.h`, `matrizdispersa.cpp`.

* **Diseño:** A diferencia de un array bidimensional dinámico (`Pelicula**`), la Matriz Dispersa solo instancia nodos (`new NodoMatriz`) cuando un cliente confirma una reserva.
* **Estructura Interna:** Posee una `Raiz` principal, enlazada a una lista lineal de **Nodos Cabecera de Filas** (eje Y) y **Nodos Cabecera de Columnas** (eje X). Cada celda interna posee enlazamiento cuádruple, requiriendo precisión algorítmica para no generar "fugas de memoria" (Memory Leaks).

#### Diagrama de Estructura

```mermaid
graph LR
    Raiz((Raiz)) -->|derecha| C1[Col 1]
    C1 -->|derecha| C2[Col 2]
    Raiz -->|abajo| F1[Fila 1]
    F1 -->|abajo| F2[Fila 2]
    
    F1 -->|derecha| A11[Nodo Asiento 1,1]
    C1 -->|abajo| A11
    
    A11 -->|izquierda| F1
    A11 -->|arriba| C1
```

#### Algoritmo de Inserción y Enlace Cuádruple

```cpp
void MatrizDispersa::reservar(int f, int c, string cliente) {
    NodoMatriz* nodoFila = crearFila(f);
    NodoMatriz* nodoCol = crearColumna(c);
    NodoMatriz* nuevo = new NodoMatriz(f, c, cliente);

    // Enlace horizontal (Fila)
    NodoMatriz* aux = nodoFila;
    while(aux->derecha != nullptr && aux->derecha->columna < c) {
        aux = aux->derecha;
    }

    nuevo->derecha = aux->derecha;
    if(aux->derecha != nullptr) aux->derecha->izquierda = nuevo;
    nuevo->izquierda = aux;
    aux->derecha = nuevo;

    // Enlace vertical (Columna)
    aux = nodoCol;
    while(aux->abajo != nullptr && aux->abajo->fila < f) {
        aux = aux->abajo;
    }

    nuevo->abajo = aux->abajo;
    if(aux->abajo != nullptr) aux->abajo->arriba = nuevo;
    nuevo->arriba = aux;
    aux->abajo = nuevo;
}
```

### 3.3 Lista Circular Simple de Listas Dobles - Promociones

**Propósito:** Almacenar campañas promocionales que puedan iterarse indefinidamente (circularidad) y que posean múltiples sub-elementos (beneficios).

**Archivos implicados:** `listapromociones.cpp`, `listabeneficios.cpp`.

* **Diseño Jerárquico:** Es una estructura anidada. La lista principal está conformada por `NodoPromocion`. Cada uno de estos nodos aloja internamente un puntero hacia una clase `ListaBeneficios` (Lista Doblemente Enlazada).

#### Diagrama de Estructura

```mermaid
graph TD
    subgraph Memoria Principal Circular Simple
        P1[Promo 1: 2x1] -->|siguiente| P2[Promo 2: Locura]
        P2 -->|siguiente| P3[Promo 3: Estudiantil]
        P3 -->|siguiente| P1
    end

    subgraph Memoria Secundaria Doble Enlazada
        P1 -.->|*beneficios| B1[Beneficio 1: Entradas]
        B1 <-->|sig / ant| B2[Beneficio 2: Poporopos]
        B2 -->|sig| Null1[nullptr]
    end
```

### 3.4 Lista Circular Doblemente Enlazada - Solicitudes

**Propósito:** Actuar como un registro (Logger) infinito de las interacciones y peticiones de los clientes (Quejas, cumpleaños, etc.).

**Archivos implicados:** `nodosolicitud.h`, `listasolicitudes.cpp`.

* **Diseño:** Posee punteros al nodo `siguiente` y al `anterior`. El último nodo se enlaza con el primero cerrando el anillo bidireccional. Su lógica soporta actualizaciones de estado (`Pendiente`, `Atendida`, etc.) solicitadas por el cliente.

#### Algoritmo de Mantenimiento de la Circularidad

```cpp
void ListaSolicitudes::registrarSolicitud(string nom, string tel, string tip, string desc, string fec) {
    Solicitud nuevaSolicitud(contador_id, nom, tel, tip, desc, fec, "Pendiente");
    NodoSolicitud* nuevoNodo = new NodoSolicitud(nuevaSolicitud);
    contador_id++;

    if (primero == nullptr) {
        primero = nuevoNodo;
        ultimo = nuevoNodo;
        primero->siguiente = primero;
        primero->anterior = primero;
    } else {
        ultimo->siguiente = nuevoNodo;
        nuevoNodo->anterior = ultimo;
        nuevoNodo->siguiente = primero;
        primero->anterior = nuevoNodo;
        ultimo = nuevoNodo;
    }
}
```

---

## 4. Módulo de Renderizado e Informes (Graphviz)

CinemaUsac incluye un módulo de análisis de memoria visual utilizando la herramienta externa **Graphviz**. Esto permite auditar la correcta asignación de punteros durante la ejecución.

### 4.1 Lógica de Exportación

La clase `PanelAdmin` lee las estructuras en RAM e inyecta sintaxis nativa de grafos `.dot` utilizando `std::ofstream`.

Para evitar colisiones de archivos o problemas de rutas absolutas, se implementaron soluciones nativas de Qt:

* `QCoreApplication::applicationDirPath()`: Define una ruta de exportación relativa al ejecutable, garantizando compatibilidad en cualquier entorno (Windows/Linux).
* `QDateTime::currentDateTime()`: Crea un "timestamp" dinámico, logrando un historial inmutable de diagramas y evitando sobreescrituras accidentales.

### 4.2 Domando el Motor Graphviz (Matriz Dispersa)

Renderizar una matriz dispersa ortogonal con Graphviz requiere sobreescribir su comportamiento gravitacional natural. Se empleó la siguiente ingeniería de código en el archivo `.dot` generado:

1. **Forzado de Cuadrícula:** Uso de `rank=same` para obligar a que cabeceras y nodos interiores compartan la coordenada Y absoluta por fila.
2. **Líneas Rectas Estrictas:** Se inyecta `splines=false` a nivel global del grafo. Esto obliga al motor a trazar vectores directos descartando el algoritmo de "evasión de obstáculos" que causaba flexiones a 90 grados al rodear asientos vacíos.
3. **Puertos de Brújula (Compass Ports):** Para evitar el cruce de aristas (edges), los punteros se dirigen específicamente a las caras del nodo: `:n` (Norte), `:s` (Sur), `:e` (Este) y `:w` (Oeste). Esto alinea perfectamente los punteros en ejes ortogonales.
4. **Cadenas Estructurales:** Se generan aristas invisibles (`style=invis, weight=1000`) para estabilizar los nodos fantasmas (asientos vacíos) sin interferir visualmente con los punteros reales de los asientos ocupados (`constraint=false`).

```cpp
// Ejemplo de exportación de punteros físicos a código Graphviz
// Conectando el asiento (f,c) con el asiento a su derecha utilizando Puertos de Brújula
archivo << "    \"A_" << f << "_" << actual->columna 
        << "\":e -> \"A_" << f << "_" << actual->derecha->columna 
        << "\":w [dir=both, constraint=false];\n";
```

---

## 5. Requisitos del Entorno

Para realizar modificaciones al código o compilar localmente, el entorno debe contar con:

1. **Framework:** Qt 6.x (Instalado vía *Qt Maintenance Tool*).
2. **Kit de Compilación:** MinGW 64-bit (GCC 13.1.0 o superior) configurado para estándar `gnu++17`.
3. **Graphviz:** `dot.exe` (Windows) o el paquete binario `dot` (Linux) registrado obligatoriamente en las variables de entorno (`PATH`) del sistema operativo anfitrión para permitir que el comando nativo `system()` renderice los reportes visuales en `.png`.
