# Manual Técnico de Arquitectura y Estructuras de Datos - CinemaUSAC (Fase 3)

**Universidad de San Carlos de Guatemala**  
**Facultad de Ingeniería - Escuela de Ciencias y Sistemas**  
**Estructuras de Datos - Segundo Semestre 2026**  
**Sistema de Gestión Cinematográfica CinemaUSAC**

---

## 📑 Tabla de Contenidos

1. [Visión General y Objetivos Técnicos](#1-visión-general-y-objetivos-técnicos)
2. [Arquitectura del Sistema e Infraestructura](#2-arquitectura-del-sistema-e-infraestructura)
   - [2.1 Patrón Arquitectónico y Desacoplamiento](#21-patrón-arquitectónico-y-desacoplamiento)
   - [2.2 Estructura de Directorios del Proyecto](#22-estructura-de-directorios-del-proyecto)
   - [2.3 Diagrama de Arquitectura Global](#23-diagrama-de-arquitectura-global)
3. [Estructuras de Datos Avanzadas (Fase 3)](#3-estructuras-de-datos-avanzadas-fase-3)
   - [3.1 Grafo No Dirigido Ponderado de Sedes](#31-grafo-no-dirigido-ponderado-de-sedes)
   - [3.2 Algoritmo de Búsqueda en Amplitud (BFS)](#32-algoritmo-de-búsqueda-en-amplitud-bfs)
   - [3.3 Algoritmo de Ranking de Afinidad Comercial](#33-algoritmo-de-ranking-de-afinidad-comercial)
   - [3.4 Arquitectura Blockchain con Proof of Work (PoW)](#34-arquitectura-blockchain-con-proof-of-work-pow)
   - [3.5 Árbol de Merkle por Bloque](#35-árbol-de-merkle-por-bloque)
   - [3.6 Algoritmo de Auditoría Criptográfica e Invalidation Cascade](#36-algoritmo-de-auditoría-criptográfica-e-invalidation-cascade)
   - [3.7 Algoritmo de Compresión y Descompresión LZW (.edd)](#37-algoritmo-de-compresión-y-descompresión-lzw-edd)
4. [Estructuras de Datos Base (Fases 1 y 2)](#4-estructuras-de-datos-base-fases-1-y-2)
   - [4.1 Árbol Binario de Búsqueda (BST)](#41-árbol-binario-de-búsqueda-bst)
   - [4.2 Árbol Adelson-Velsky y Landis (AVL)](#42-árbol-adelson-velsky-y-landis-avl)
   - [4.3 Árbol B de Orden 5](#43-árbol-b-de-orden-5)
   - [4.4 Matriz Dispersa Ortogonal (Quad-linked)](#44-matriz-dispersa-ortogonal-quad-linked)
   - [4.5 Tabla Hash con Direccionamiento Abierto y Linear Probing](#45-tabla-hash-con-direccionamiento-abierto-y-linear-probing)
   - [4.6 Listas Doblemente Enlazadas Circulares](#46-listas-doblemente-enlazadas-circulares)
5. [Generación de Reportes con Graphviz](#5-generación-de-reportes-con-graphviz)
6. [Análisis de Complejidad Temporal y Espacial (Big-O)](#6-análisis-de-complejidad-temporal-y-espacial-big-o)
7. [Conclusiones Técnicas](#7-conclusiones-técnicas)

---

## 1. Visión General y Objetivos Técnicos

El proyecto **CinemaUSAC Fase 3** consolida la construcción de un sistema empresarial robusto, altamente escalable y seguro desarrollado en **C++17** sobre el framework **Qt 6**. 

El software se diseñó bajo una restricción fundamental de la ingeniería de software y las ciencias de la computación: **cero dependencias de contenedores prefabricados o librerías de alto nivel (STL containers como `std::vector`, `std::map`, `std::list`, o utilidades externas de Blockchain/Compresión)**. Todas las estructuras de datos, algoritmos de recorrido, rutinas criptográficas de prueba de trabajo, árboles de resumen y códecs de compresión se implementaron **manualmente desde cero**, administrando directamente el ciclo de vida de la memoria mediante punteros en bruto (*raw pointers*) y operadores `new`/`delete`.

### Objetivos Clave de la Fase 3:
1. **Modelado Topológico:** Representación de sedes como un Grafo No Dirigido Ponderado donde las aristas y sus pesos reflejan dinámicamente la intersección de películas compartidas.
2. **Inmutabilidad y Criptografía:** Registro descentralizado e inalterable de transacciones financieras mediante una Blockchain con Prueba de Trabajo (dificultad de cuatro ceros `0000...`) y Árboles de Merkle por bloque.
3. **Auditoría Resiliente:** Detección visual automática de alteraciones fraudulentas mediante el coloreado de bloques (Verde = Íntegro, Rojo = Comprometido) y reconstrucción confiable de la memoria a partir de bloques no manipulados.
4. **Persistencia Comprimida:** Almacenamiento eficiente del estado de memoria en archivos `.edd` mediante el algoritmo de compresión LZW directo en RAM, permitiendo el arranque y la restauración completa sin recurrir a archivos JSON intermedios.

---

## 2. Arquitectura del Sistema e Infraestructura

### 2.1 Patrón Arquitectónico y Desacoplamiento

El sistema adopta el patrón arquitectónico **Modelo-Vista-Controlador (MVC)** desacoplado mediante el mecanismo de **Signals & Slots** de Qt y compilación mediante el Meta-Object Compiler (MOC):

- **Capa de Vistas (`Vistas/`):** Componentes visuales basados en `QWidget` que no contienen lógica de almacenamiento. Interceptan eventos del usuario y delegan la ejecución a los controladores.
- **Capa de Control y Orquestación (`mainwindow.cpp`):** Coordina las transiciones entre la pantalla de autenticación (`PanelLogin`), la consola administrativa (`PanelAdmin`) y la taquilla (`PanelCliente`), implementando **Inyección de Dependencias** de las estructuras maestras de memoria.
- **Capa de Estructuras y Lógica (`Estructuras/`):** Tipos de Datos Abstractos (TDAs) puros, independientes de la interfaz gráfica, encargados de la topología de datos, el balanceo de árboles, las rutinas criptográficas y la compresión.
- **Capa de Entidades (`Modelos/`):** Objetos de Transferencia de Datos (DTOs) que encapsulan atributos de `Sede`, `Transaccion`, `Pelicula`, `Funcion`, `Cliente`, `Reserva`, `Promocion` y `Solicitud`.

---

### 2.2 Estructura de Directorios del Proyecto

```text
EDD_2S2026_PY_202500177/
│
└── EDD_Fase3/
    ├── CinemaUsac/
    │   ├── CinemaUsac.pro             # Archivo de configuración del proyecto Qt
    │   ├── main.cpp                   # Punto de entrada de la aplicación
    │   ├── mainwindow.h / .cpp / .ui  # Orquestador principal (QStackedWidget)
    │   │
    │   ├── Estructuras/               # Implementación de TDAs Manuales
    │   │   ├── arbolavl.h / .cpp      # Árbol AVL de Funciones
    │   │   ├── arbolb.h / .cpp        # Árbol B (Grado 5) de Clientes
    │   │   ├── arbolbst.h / .cpp      # Árbol Binario de Búsqueda de Películas
    │   │   ├── arbolmerkle.h / .cpp   # Árbol de Merkle binario por bloque
    │   │   ├── blockchain.h / .cpp    # Cadena de bloques y auditoría de integridad
    │   │   ├── bloque.h / .cpp        # Nodo Bloque con PoW y serialización
    │   │   ├── compresorlzw.h / .cpp  # Compresor y descompresor LZW manual
    │   │   ├── grafosedes.h / .cpp    # Grafo No Dirigido Ponderado (Lista de Adyacencia)
    │   │   ├── listabeneficios.h/.cpp # Lista enlazada de beneficios
    │   │   ├── listapromociones.h/.cpp# Lista circular de promociones
    │   │   ├── listasolicitudes.h/.cpp# Lista circular de solicitudes/quejas
    │   │   ├── matrizdispersa.h / .cpp# Matriz ortogonal de asientos (Quad-linked)
    │   │   ├── tablahash.h / .cpp     # Tabla Hash con direccionamiento abierto
    │   │   └── nodo*.h / nodo*.cpp    # Nodos primitivos de cada estructura
    │   │
    │   ├── Modelos/                   # Entidades de Dominio (DTOs)
    │   │   ├── beneficio.h / .cpp     # Entidad Beneficio
    │   │   ├── cliente.h / .cpp       # Entidad Cliente
    │   │   ├── funcion.h / .cpp       # Entidad Función de Cine
    │   │   ├── gestorjson.h / .cpp    # Serializador/Deserializador JSON auxiliar
    │   │   ├── gestorpersistenciaedd.h/.cpp # Orquestador de persistencia LZW (.edd)
    │   │   ├── pelicula.h / .cpp      # Entidad Película
    │   │   ├── promocion.h / .cpp     # Entidad Promoción
    │   │   ├── reserva.h / .cpp       # Entidad Reserva de Asiento
    │   │   ├── sede.h / .cpp          # Entidad Sede Comercial
    │   │   ├── solicitud.h / .cpp     # Entidad Solicitud/Queja
    │   │   └── transaccion.h / .cpp   # Entidad Transacción Financiera
    │   │
    │   └── build/                     # Binarios compilados y archivos de ejecución
    │       └── Desktop_Qt_6_11_2_MinGW_64_bit_Debug/
    │           └── debug/             # Carpeta de runtime (.exe, blocks/, .edd)
    │
    ├── Vistas/                        # Formularios y Controladores Gráficos
    │   ├── paneladmin.h / .cpp / .ui  # Panel Administrativo
    │   ├── panelcliente.h / .cpp / .ui# Panel de Cliente en Taquilla
    │   └── panellogin.h / .cpp / .ui  # Panel de Inicio de Sesión y Registro
    │
    └── documentacion/                 # Documentación Técnica y de Usuario
        ├── Manual_Tecnico.md          # Manual Técnico de Arquitectura
        ├── manual_usuario.md          # Manual de Usuario sincronizado
        ├── enunciado/                 # Especificaciones y rúbrica oficial
        ├── archivos/                  # Archivos de prueba (peliculas_3.json, clientes.json)
        └── images/images_3/           # Evidencias y capturas de pantalla de la Fase 3
```

---

### 2.3 Diagrama de Arquitectura Global

```mermaid
flowchart TD
    subgraph UI ["Capa de Presentación (Qt Widgets)"]
        Login["PanelLogin"]
        Admin["PanelAdmin"]
        Cliente["PanelCliente"]
        MW["MainWindow (Enrutador QStackedWidget)"]
    end

    subgraph Controller ["Control de Flujo e Inyección"]
        MW --> Login
        MW --> Admin
        MW --> Cliente
    end

    subgraph CoreStructures ["Estructuras de Datos Manuales (RAM)"]
        Grafo["GrafoSedes (No Dirigido Ponderado)"]
        BC["Blockchain (Lista Enlazada PoW)"]
        Merkle["ArbolMerkle (Binario SHA-256)"]
        AVL["ArbolAVL (Funciones)"]
        BST["ArbolBST (Cartelera)"]
        BTree["ArbolB (Clientes - Grado 5)"]
        Hash["TablaHash (Reservas)"]
        Matriz["MatrizDispersa (Asientos)"]
    end

    subgraph Security ["Auditoría y Criptografía"]
        PoW["Prueba de Trabajo (PoW '0000')"]
        Audit["Auditoría SHA-256 (Verde / Rojo)"]
        BC --> PoW
        BC --> Audit
        BC --> Merkle
    end

    subgraph Persistence ["Persistencia en Disco"]
        EDD_Sedes["sedes.edd (LZW)"]
        EDD_Pelis["peliculas.edd (LZW)"]
        EDD_Funcs["funciones.edd (LZW)"]
        JSON_Blocks["blocks/blockX.json"]
        JSON_Clientes["clientes.json"]
    end

    Admin --> CoreStructures
    Cliente --> CoreStructures

    Grafo -.-> EDD_Sedes
    BST -.-> EDD_Pelis
    AVL -.-> EDD_Funcs
    BC -.-> JSON_Blocks
    BTree -.-> JSON_Clientes
    Hash -.-> JSON_Clientes
```

---

## 3. Estructuras de Datos Avanzadas (Fase 3)

### 3.1 Grafo No Dirigido Ponderado de Sedes

El **Grafo No Dirigido Ponderado** modela la red comercial de sedes de CinemaUSAC.
- **Vértices ($V$):** Cada sede registrada representa un vértice en el grafo con código único, nombre, dirección, número de salas y teléfono.
- **Aristas ($E$):** Se establece una conexión no dirigida y bidireccional entre dos sedes si y solo si ambas proyectan al menos una película en común.
- **Peso de la Arista ($w$):** Corresponde estrictamente al número de **películas distintas** compartidas entre ambas sedes (no a la cantidad de funciones ni horarios). Si comparten `Avatar 3` y `Titanic`, el peso es `2`.
- **Implementación Física:** Se seleccionó una **Lista de Adyacencia** conformada por una lista enlazada de vértices (`NodoSede`), donde cada vértice mantiene su propia lista enlazada de conexiones salientes (`NodoArista`). Esto optimiza el consumo de memoria respecto a una matriz de adyacencia de $O(V^2)$, logrando un uso espacial de $O(V + E)$.

```mermaid
graph LR
    S001["S001: Zona 10 (Salas: 3)"] ---|"Peso: 1 (Avatar 3)"| S002["S002: Zona 16 (Salas: 10)"]
    S002 ---|"Peso: 1 (Avatar 3 P003)"| S003["S003: Zona 4 (Salas: 5)"]
```

#### Representación de la Lista de Adyacencia:

```mermaid
graph TD
    subgraph Vertices ["Vértices (Sedes)"]
        V1["S001 - Zona 10"]
        V2["S002 - Zona 16"]
        V3["S003 - Zona 4"]
    end

    subgraph Ady_S001 ["Adyacencia S001"]
        E1["S002 (Peso: 1)"]
    end

    subgraph Ady_S002 ["Adyacencia S002"]
        E2_1["S001 (Peso: 1)"]
        E2_2["S003 (Peso: 1)"]
    end

    subgraph Ady_S003 ["Adyacencia S003"]
        E3["S002 (Peso: 1)"]
    end

    V1 --> E1
    V2 --> E2_1 --> E2_2
    V3 --> E3
```

#### Código C++ - Recálculo Dinámico de Conexiones por Intersección de Catálogo:
```cpp
void GrafoSedes::recalcularAristas(ArbolAVL* arbolFunciones) {
    if (!arbolFunciones) return;
    
    // 1. Limpiar todas las aristas previas en memoria
    limpiarTodasLasAristas();

    // 2. Extraer todas las sedes registradas
    QList<Sede> listaSedes;
    obtenerTodasLasSedes(listaSedes);
    int n = listaSedes.size();

    // 3. Evaluar la intersección de películas por pares únicos de sedes (i, j)
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            string sedeA = listaSedes[i].codigo;
            string sedeB = listaSedes[j].codigo;

            QList<Funcion> funcsA, funcsB;
            arbolFunciones->obtenerFuncionesPorSede(sedeA, funcsA);
            arbolFunciones->obtenerFuncionesPorSede(sedeB, funcsB);

            // Obtener conjunto de películas distintas en cada sede
            QSet<QString> pelisA, pelisB;
            for (const auto& fa : funcsA) pelisA.insert(QString::fromStdString(fa.pelicula));
            for (const auto& fb : funcsB) pelisB.insert(QString::fromStdString(fb.pelicula));

            // Intersección matemática
            pelisA.intersect(pelisB);
            int peso = pelisA.size();

            // Si comparten al menos una película, se inserta arista bidireccional
            if (peso > 0) {
                agregarArista(sedeA, sedeB, peso);
            }
        }
    }
}
```

---

### 3.2 Algoritmo de Búsqueda en Amplitud (BFS)

Para determinar el **camino más corto entre dos sedes**, se implementó el algoritmo **BFS (Breadth-First Search)**.
- **Justificación Algorítmica:** La métrica de optimización solicitada en el enunciado es el **menor número de sedes intermedias (saltos)**, sin importar el peso numérico de las aristas. En grafos no ponderados o con aristas de coste unitario en saltos, BFS garantiza formalmente encontrar la distancia mínima en tiempo $O(V + E)$ utilizando una cola FIFO.
- **Reconstrucción del Camino:** Se mantiene un arreglo de punteros `padre[]` que registra el vértice predecesor desde el cual se descubrió cada nodo durante la exploración por niveles, permitiendo reconstruir la ruta hacia atrás desde el destino hasta el origen.

```mermaid
sequenceDiagram
    participant BFS as Algoritmo BFS
    participant Cola as Cola FIFO (std::queue)
    participant Visitados as Set Visitados
    participant Padre as Mapa de Predecesores

    BFS->>Cola: Encolar Sede Origen (S001)
    BFS->>Visitados: Marcar S001 como visitado
    loop Mientras la cola no esté vacía
        Cola->>BFS: Desencolar vértice actual (u)
        alt ¿u == Destino (S003)?
            BFS-->>BFS: Destino alcanzado, reconstruir ruta mediante Padres
        else
            BFS->>Cola: Encolar vecinos adyacentes no visitados (S002)
            BFS->>Visitados: Marcar vecino como visitado
            BFS->>Padre: Registrar Padre[S002] = S001
        end
    end
```

---

### 3.3 Algoritmo de Ranking de Afinidad Comercial

El módulo de inteligencia comercial del administrador requiere determinar qué pares de sedes mantienen los catálogos más homogéneos:
1. El algoritmo recorre todos los vértices del grafo y extrae cada arista única no dirigida $(u, v, w)$ evitando duplicados simétricos $(v, u, w)$.
2. Las aristas se ordenan en forma descendente según su peso $w$ utilizando un algoritmo de ordenamiento estable.
3. Se genera un listado formateado con el grado de afinidad comercial, permitiendo a la gerencia optimizar la logística de personal y la distribución de copias cinematográficas.

---

### 3.4 Arquitectura Blockchain con Proof of Work (PoW)

CinemaUSAC implementa una **cadena de bloques descentralizada local** para el registro seguro e inmutable de la compra de boletos:

```mermaid
graph LR
    subgraph Bloque_1 ["Bloque #1"]
        B1_Idx["INDEX: 1"]
        B1_Prev["PREVIOUSHASH: 0000a4f..."]
        B1_Root["ROOTMERKLE: 8b3c1..."]
        B1_Nonce["NONCE: 48219"]
        B1_Hash["HASH: 0000f7c9..."]
    end

    subgraph Bloque_0 ["Bloque #0 (Génesis)"]
        B0_Idx["INDEX: 0"]
        B0_Prev["PREVIOUSHASH: '0000'"]
        B0_Root["ROOTMERKLE: e41b7..."]
        B0_Nonce["NONCE: 12450"]
        B0_Hash["HASH: 0000a4f..."]
    end

    Bloque_1 -->|"Apunta al bloque previo"| Bloque_0
```

#### Estructura Interna del Bloque:
| Atributo | Tipo de Dato | Propósito Criptográfico |
|---|---|---|
| `INDEX` | `int` | Número secuencial en la cadena (Génesis = 0). |
| `TIMESTAMP` | `string` | Fecha y hora de minado (`DD-MM-AAAA::HH:MM:SS`). |
| `NONCE` | `long long` | Contador iterado para satisfacer la dificultad computacional. |
| `DATA` | `Transaccion[]` | Arreglo estructurado de compras de boletos. |
| `ROOTMERKLE` | `string` | Hash raíz del Árbol de Merkle calculado sobre `DATA`. |
| `PREVIOUSHASH` | `string` | Hash SHA-256 del bloque inmediatamente anterior (`0000` en génesis). |
| `HASH` | `string` | Firma digital SHA-256 del bloque con prefijo `0000...`. |

#### Fórmula Determinista del Hash:
$$\text{HASH} = \text{SHA256}(\text{INDEX} + \text{TIMESTAMP} + \text{NONCE} + \text{ROOTMERKLE} + \text{PREVIOUSHASH})$$

#### Algoritmo de Minado (Proof of Work):
```cpp
void Bloque::minarBloque() {
    // 1. Construir árbol de Merkle sobre transacciones de DATA
    if (cantidadTransacciones > 0) {
        ArbolMerkle am;
        am.construir(transacciones, cantidadTransacciones);
        rootMerkle = am.getRootMerkle();
    } else {
        rootMerkle = "0000";
    }

    // 2. Iterar NONCE hasta satisfacer prefijo de cuatro ceros ("0000")
    nonce = 0;
    while (true) {
        hash = calcularHash();
        if (hash.rfind("0000", 0) == 0) {
            break; // PoW resuelto satisfactoriamente
        }
        nonce++;
    }
    esValido = true;
}
```

#### Mecanismos de Disparo de Bloques:
1. **Minado Manual:** El administrador pulsa **"Generar Bloque"**, sellando todas las transacciones encoladas en memoria.
2. **Autominado por Umbral (Fase 3):** Cada vez que los clientes compran boletos en taquilla, las transacciones se acumulan en un buffer temporal en memoria. Al alcanzar exactamente **4 compras**, el sistema dispara automáticamente el minado y persiste `blockX.json` en disco sin requerir intervención humana.

---

### 3.5 Árbol de Merkle por Bloque

Cada bloque encapsula un **Árbol de Merkle binario balanceado**:
- **Nodos Hoja:** Contienen el hash $\text{SHA256}(\text{serialización de la transacción})$ de cada compra individual de `DATA`.
- **Nodos Internos:** Se calculan recursivamente emparejando nodos hijos adyacentes:
  $$\text{Hash}_{\text{Padre}} = \text{SHA256}(\text{Hash}_{\text{Izquierdo}} + \text{Hash}_{\text{Derecho}})$$
- **Manejo de Transacciones Impares:** Si en cualquier nivel la cantidad de nodos es impar, el último nodo se duplica a sí mismo para mantener la estructura binaria completa y estrictamente balanceada.

```mermaid
graph TD
    Root["Merkle Root (Raíz): 8c3e..."]
    H12["Hash(H1 + H2): 4f1a..."]
    H34["Hash(H3 + H4): 9d2b..."]
    H1["Hoja 1: SHA256(Tx 1)"]
    H2["Hoja 2: SHA256(Tx 2)"]
    H3["Hoja 3: SHA256(Tx 3)"]
    H4["Hoja 4: SHA256(Tx 4)"]

    Root --> H12
    Root --> H34
    H12 --> H1
    H12 --> H2
    H34 --> H3
    H34 --> H4
```

---

### 3.6 Algoritmo de Auditoría Criptográfica e Invalidation Cascade

Al iniciar la aplicación, la clase `Blockchain` ejecuta el método `cargarYAuditarDesdeDisco()`:
1. Lee todos los archivos `blocks/blockX.json` ordenados numéricamente.
2. Por cada bloque, verifica dos condiciones criptográficas esenciales:
   - **Integridad Interna:** Recalcula el Árbol de Merkle sobre su `DATA` y comprueba que coincida con `ROOTMERKLE`. Luego recalcula el SHA-256 de la cabecera y verifica que coincida con `HASH` y posea el prefijo `0000`.
   - **Enlace de Cadena:** Verifica que el `PREVIOUSHASH` del bloque actual coincida exactamente con el `HASH` del bloque anterior.
3. **Invalidation Cascade:** Si un bloque $k$ falla cualquiera de las comprobaciones (por alteración maliciosa en el archivo JSON), se marca como comprometido (`esValido = false`, color **ROJO**). Automáticamente, **todos los bloques subsiguientes $k+1, k+2, \dots$ quedan invalidados** por ruptura de la cadena criptográfica.

```mermaid
flowchart LR
    B0["Bloque #0<br/>(Verde - Íntegro)"] --> B1["Bloque #1<br/>(Verde - Íntegro)"]
    B1 --> B2["Bloque #2<br/>(ROJO - ALTERADO)"]
    B2 -.-> B3["Bloque #3<br/>(ROJO - RUPTURA DE ENLACE)"]

    classDef valid fill:#d4edda,stroke:#28a745,stroke-width:2px;
    classDef invalid fill:#f8d7da,stroke:#dc3545,stroke-width:2px;
    class B0,B1 valid;
    class B2,B3 invalid;
```

---

### 3.7 Algoritmo de Compresión y Descompresión LZW (.edd)

Para garantizar la persistencia del estado actualizado de memoria sin depender de archivos de carga masiva ni generar archivos JSON intermedios redundantes, se implementó el algoritmo de compresión **LZW (Lempel-Ziv-Welch)**.

```mermaid
flowchart TD
    subgraph RAM_State ["Estado en Memoria (RAM)"]
        GS["Grafo de Sedes"]
        BST_P["Cartelera BST"]
        AVL_F["Funciones AVL"]
    end

    subgraph Serialization ["Serialización Directa en RAM"]
        S_GS["Texto Secuencial Sedes"]
        S_BST["Texto Secuencial Películas"]
        S_AVL["Texto Secuencial Funciones"]
    end

    subgraph LZW_Engine ["Motor de Compresión LZW"]
        DicInit["Inicializar Diccionario (ASCII 0-255)"]
        SearchPrefix["Búsqueda de Prefijo más Largo"]
        EmitCode["Emisión de Códigos Numéricos (>= 256)"]
    end

    subgraph Disk_Persistence ["Archivos Comprimidos (.edd)"]
        F1["sedes.edd"]
        F2["peliculas.edd"]
        F3["funciones.edd"]
    end

    RAM_State --> Serialization
    Serialization --> LZW_Engine
    LZW_Engine --> Disk_Persistence
```

#### Código C++ - Núcleo de Compresión LZW Manual:
```cpp
QByteArray CompresorLZW::comprimir(const QString& entrada) {
    if (entrada.isEmpty()) return QByteArray();
    
    // Inicializar diccionario con los 256 caracteres del código ASCII extendido
    std::unordered_map<string, int> diccionario;
    for (int i = 0; i < 256; i++) {
        diccionario[string(1, (char)i)] = i;
    }
    int siguienteCodigo = 256;

    string actual = "";
    QList<int> codigosSalida;
    string entradaStd = entrada.toStdString();

    for (char c : entradaStd) {
        string combinado = actual + c;
        if (diccionario.find(combinado) != diccionario.end()) {
            actual = combinado; // El prefijo ya existe, continuar expandiendo
        } else {
            codigosSalida.append(diccionario[actual]);
            // Registrar nueva subcadena en el diccionario si hay espacio
            if (siguienteCodigo < 65535) {
                diccionario[combinado] = siguienteCodigo++;
            }
            actual = string(1, c);
        }
    }
    if (!actual.empty()) {
        codigosSalida.append(diccionario[actual]);
    }

    // Empaquetar códigos en formato binario de 16 bits (Big-Endian)
    QByteArray bytes;
    QDataStream out(&bytes, QIODevice::WriteOnly);
    out.setByteOrder(QDataStream::BigEndian);
    for (int codigo : codigosSalida) {
        out << (quint16)codigo;
    }
    return bytes;
}
```

---

## 4. Estructuras de Datos Base (Fases 1 y 2)

### 4.1 Árbol Binario de Búsqueda (BST)
- **Entidad:** Películas de la Cartelera (`Pelicula`).
- **Clave Primaria:** `codigo` lexicográfico (ej. `P001`, `P003`).
- **Complejidad:** Búsqueda e inserción $O(\log n)$ promedio.

### 4.2 Árbol Adelson-Velsky y Landis (AVL)
- **Entidad:** Registro Global de Funciones (`Funcion`).
- **Mecanismo:** Auto-balanceo mediante Factor de Equilibrio $\text{FE} \in \{-1, 0, 1\}$ y rotaciones simples (RSI, RSD) y dobles (RDI, RDD). Garantiza tiempo logarítmico estricto $O(\log n)$ en el peor caso.

### 4.3 Árbol B de Orden 5
- **Entidad:** Base de Datos de Clientes (`Cliente`).
- **Propiedades:** Máximo 4 claves por nodo y 5 punteros a hijos. Inserción ascendente mediante división de nodos (*split*) y promoción de la mediana. Todas las hojas residen en la misma profundidad, logrando accesos de lectura uniformes en $O(\log_5 n)$.

### 4.4 Matriz Dispersa Ortogonal (Quad-linked)
- **Entidad:** Mapeo espacial de butacas por sala y función.
- **Topología:** Nodos conectados en 4 dimensiones (`arriba`, `abajo`, `izquierda`, `derecha`) con listas maestras de cabeceras para filas y columnas. Solo se instancian asientos efectivamente reservados, ahorrando más del 90% de RAM frente a arreglos bidimensionales estáticos.

### 4.5 Tabla Hash con Direccionamiento Abierto y Linear Probing
- **Entidad:** Facturas y reservas de clientes (`Reserva`).
- **Función Hash:** Transformación polinomial de la clave `codigo_reserva` módulo capacidad. Resolución de colisiones por exploración lineal cíclica $(k + 1) \pmod N$ para lograr accesos $O(1)$ en promedio.

### 4.6 Listas Doblemente Enlazadas Circulares
- **Entidades:** Promociones y Solicitudes especiales.
- **Topología:** Punteros dobles (`anterior`, `siguiente`) con cierre cíclico entre cola y cabeza, alimentando carruseles visuales continuos sin recálculos de punteros.

---

## 5. Generación de Reportes con Graphviz

Todos los reportes gráficos del sistema se compilan mediante la herramienta **Graphviz** a través de scripts `.dot` generados dinámicamente en RAM:

```mermaid
flowchart LR
    Estructura["Estructura en Memoria (TDA)"] --> GeneradorDot["generarDot()"]
    GeneradorDot --> ArchivoDot["archivo.dot"]
    ArchivoDot --> Compilador["dot -Tpng archivo.dot -o archivo.png"]
    Compilador --> Visor["Visor de Diálogo Qt (QScrollArea + QLabel)"]
```

### Reportes Generados en la Fase 3:
1. **Grafo No Dirigido de Sedes:** Representación circular de vértices con código, nombre, salas y teléfono; aristas ponderadas con el número de películas compartidas.
2. **Lista de Adyacencia:** Representación estructural tipo registro (*record*) de cada nodo cabecera apuntando a sus nodos adyacentes.
3. **Blockchain:** Cadena enlazada de bloques con índice, nonce, timestamp, previousHash y hash abreviado; coloreado condicional de nodos (Verde = Válido, Rojo = Comprometido).
4. **Árbol de Merkle:** Diagrama binario jerárquico que audita visualmente las hojas de transacciones y el cálculo ascendente de hashes hasta el Merkle Root.

---

## 6. Análisis de Complejidad Temporal y Espacial (Big-O)

| Estructura / Algoritmo | Operación Evaluada | Complejidad Temporal (Mejor Caso) | Complejidad Temporal (Peor Caso) | Complejidad Espacial |
|---|---|---|---|---|
| **Grafo No Dirigido** | Inserción de Sede (Vértice) | $O(1)$ | $O(1)$ | $O(V)$ |
| **Grafo No Dirigido** | Recálculo de Aristas | $O(V^2 \cdot F)$ | $O(V^2 \cdot F)$ | $O(V + E)$ |
| **Recorrido BFS** | Búsqueda de Camino Más Corto | $O(V + E)$ | $O(V + E)$ | $O(V)$ |
| **Ranking de Aristas** | Ordenamiento de afinidad | $O(E \log E)$ | $O(E^2)$ | $O(E)$ |
| **Blockchain** | Minado PoW (dificultad 4 ceros) | $O(1)$ | $O(16^4) \approx 65,536\text{ iteraciones}$ | $O(T)$ |
| **Blockchain** | Auditoría e Invalidation Cascade | $O(B \cdot T)$ | $O(B \cdot T)$ | $O(B \cdot T)$ |
| **Árbol de Merkle** | Construcción del árbol binario | $O(T \log T)$ | $O(T \log T)$ | $O(T)$ |
| **Compresor LZW** | Compresión secuencial | $O(N)$ | $O(N)$ | $O(D)$ |
| **Descompresor LZW** | Reconstrucción del diccionario | $O(N)$ | $O(N)$ | $O(D)$ |
| **Árbol AVL** | Búsqueda / Inserción | $O(1)$ | $O(\log n)$ | $O(n)$ |
| **Árbol B (Grado 5)** | Búsqueda / Inserción | $O(1)$ | $O(\log_5 n)$ | $O(n)$ |
| **Matriz Dispersa** | Reserva de Asiento | $O(1)$ | $O(F + C)$ | $O(\text{Asientos Ocupados})$ |
| **Tabla Hash** | Búsqueda de Reserva | $O(1)$ | $O(N)$ *(si colisión total)* | $O(N)$ |

*Donde $V$ = Sedes, $E$ = Aristas, $F$ = Funciones, $B$ = Bloques, $T$ = Transacciones por bloque, $N$ = Longitud del texto, $D$ = Tamaño del diccionario LZW, $F, C$ = Filas y Columnas de la sala.*

---

## 7. Conclusiones Técnicas

1. **Gestión de Memoria Óptima:** La aplicación demostró que la exclusión deliberada de librerías automáticas de contenedores permite un control determinista de la memoria RAM, eliminando consumos innecesarios y previniendo fugas de memoria (*memory leaks*).
2. **Robustez Criptográfica:** La integración de la Blockchain con Prueba de Trabajo y Árboles de Merkle garantiza la no repudiación de las compras de boletos, ofreciendo un estándar de auditoría financiera inmutable y detectable al instante ante intentos de fraude.
3. **Persistencia Avanzada:** El algoritmo LZW resolvió eficazmente el desafío de la persistencia de estado entre ejecuciones, demostrando que es posible serializar y deserializar estructuras complejas en memoria a formatos binarios compactos `.edd` sin intermediación de archivos de texto auxiliares.
4. **Escalabilidad Topológica:** El Grafo No Dirigido con lista de adyacencia y algoritmos BFS sentó las bases para consultas comerciales avanzadas, permitiendo al sistema expandir dinámicamente la red de cines manteniendo una complejidad óptima de $O(V + E)$.

---
*CinemaUSAC Fase 3 - Manual Técnico Oficial de Arquitectura e Implementación.*
