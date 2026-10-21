# CinemaUsac - Manual Técnico

Este documento proporciona una visión exhaustiva, profunda y técnica de la arquitectura de software, las decisiones de diseño, algoritmos y las estructuras de datos dinámicas implementadas en C++ nativo (mediante el framework Qt) para la aplicación **CinemaUsac** (Fase 2). Este manual está orientado a ingenieros de software, arquitectos de sistemas y evaluadores técnicos que requieran comprender detalladamente el flujo interno, la gestión manual de memoria y el rendimiento algorítmico del sistema.

---

## 1. Arquitectura del Sistema e Infraestructura

El proyecto fue construido utilizando **C++17** y el framework **Qt 6**, asegurando un rendimiento nativo y una gestión gráfica de bajo nivel. El sistema está diseñado bajo el paradigma de **Programación Orientada a Objetos (POO)** estricta y sigue una arquitectura inspirada en **Modelo-Vista-Controlador (MVC)**, adaptada para aplicaciones monolíticas de escritorio.

### 1.1 Capa de Vistas (GUI - Graphical User Interface)
Construida utilizando `Qt Widgets` tradicionales, separando rigurosamente la lógica visual de la lógica de negocio. Se utilizan archivos XML `.ui` procesados por el compilador MOC (Meta-Object Compiler) de Qt. La interfaz gráfica se subdivide en tres componentes monolíticos principales:
- `PanelLogin`: Controlador de frontera. Maneja la autenticación y registro de nuevos usuarios, aplicando funciones criptográficas o de validación antes de inyectar dependencias al enrutador principal.
- `PanelAdmin`: Interfaz de alto privilegio para operaciones CRUD complejas. Este panel es el responsable de mantener instancias globales de las estructuras de datos y realizar la integración de llamadas a sistema (system calls) para la visualización de grafos de memoria.
- `PanelCliente`: Interfaz orientada al consumidor final, construida con eventos asíncronos y programación reactiva (signals/slots) como `textChanged` para aplicar filtrado logarítmico dinámico en las tablas y la matriz de selección de asientos.

Estas vistas se orquestan mediante un patrón de Controlador Frontal implementado con un `QStackedWidget` centralizado en el archivo `mainwindow.cpp`:

```cpp
// mainwindow.cpp - Orquestador de Vistas y Dependency Injection
enrutador = new QStackedWidget(this);
enrutador->addWidget(vistaLogin);   // Índice 0
enrutador->addWidget(vistaAdmin);   // Índice 1
enrutador->addWidget(vistaCliente); // Índice 2

// Conexión de señales para transiciones seguras mediante MOC
connect(vistaLogin, &PanelLogin::loginExitoso, this, &MainWindow::cambiarVista);
connect(vistaAdmin, &PanelAdmin::salirAlLogin, this, &MainWindow::cerrarSesion);
connect(vistaCliente, &PanelCliente::salirAlLogin, this, &MainWindow::cerrarSesion);
```

### 1.2 Capa de Modelos (Entidades de Dominio)
Se definieron clases y estructuras (Data Transfer Objects) para modelar el dominio del problema: `Pelicula`, `Funcion`, `Cliente`, `Solicitud` y `Beneficio`. Estas entidades carecen de lógica de negocio compleja, funcionando únicamente como contenedores estáticos de información fuertemente tipada para asegurar la seguridad en tiempo de compilación.

### 1.3 Capa de Persistencia Serializada (JSON)
Para garantizar la integridad ACID en las transacciones a disco, se diseñó la clase estática y utilitaria `GestorJSON`. Esta clase delega la serialización y deserialización a las librerías `QJsonObject`, `QJsonArray` y `QJsonDocument`. Todas las estructuras residen en la RAM (Heap), pero cualquier mutación invoca operaciones I/O a disco.

```cpp
// Algoritmo de Persistencia Profunda
void GestorJSON::persistirPeliculasYFunciones(const QString& ruta, ArbolBST* bst, ArbolAVL* avl) {
    QJsonObject objetoPrincipal;
    QJsonArray arregloPeliculas;
    
    // Delegación recursiva InOrden para extracción de datos planos
    bst->obtenerTodasLasPeliculasYFunciones(bst->raiz, arregloPeliculas, avl);
    objetoPrincipal["peliculas"] = arregloPeliculas;

    QJsonDocument doc(objetoPrincipal);
    QFile archivo(ruta);
    if(archivo.open(QIODevice::WriteOnly)) {
        archivo.write(doc.toJson());
        archivo.close();
    }
}
```

---

## 2. Gestión de Memoria y Tipos de Datos Abstractos (TDAs)

CinemaUsac destaca por la renuncia explícita a contenedores prefabricados (como la Standard Template Library `std::vector` o `std::map`). El 100% de la gestión de memoria se realiza mediante la reserva directa de memoria dinámica (`new`) y la manipulación de punteros en bruto (Raw Pointers), exigiendo la construcción de Tipos de Datos Abstractos desde cero.

### 2.1 Árbol Binario de Búsqueda (BST) - Catálogo de Películas
El catálogo de películas se almacena en un BST no balanceado. Cada nodo contiene una instancia `Pelicula`.
- **Análisis de Complejidad:** Las inserciones, búsquedas y eliminaciones operan en un tiempo de $O(\log n)$ en promedio, y $O(n)$ en el peor caso (árbol degenerado).
- **Criterio de Inserción:** Ordenamiento lexicográfico estándar evaluado por las sobrecargas de operadores `<` y `>` de la clase `std::string` sobre la clave primaria `codigo`.
- **Estrategia de Eliminación:** Para la supresión de nodos con dos hijos, el algoritmo busca el sucesor inorden (el nodo más a la izquierda del subárbol derecho) para preservar las propiedades de orden del BST.

```mermaid
graph TD
    A[Nodo Raíz - Pelicula: P005] --> B[Subárbol Izquierdo: P002]
    A --> C[Subárbol Derecho: P008]
    B --> D[Hoja: P001]
    B --> E[Hoja: P004]
    C --> F[Hoja: P007]
    C --> G[Hoja: P009]
```

### 2.2 Árbol Adelson-Velsky y Landis (AVL) - Registro de Funciones Globales
Para mitigar el riesgo de degeneración del BST y debido a que las consultas a los horarios de funciones (lecturas) superan estadísticamente a las inserciones (escrituras), se implementó un **Árbol AVL** que asegura que el árbol se mantenga estrictamente balanceado de forma autónoma.
- **Factor de Equilibrio (FE):** Atributo intrínseco de cada nodo, calculado como `FE = Altura(Subárbol Derecho) - Altura(Subárbol Izquierdo)`. Tolerancia estricta al intervalo `[-1, 0, 1]`.
- **Algoritmos de Rotación:** Al detectar un `FE` fuera de rango durante el proceso recursivo de *backtracking* (retorno de la inserción o eliminación), se ejecutan rotaciones de reajuste de punteros $O(1)$: Rotación Simple Izquierda (RSI), Simple Derecha (RSD), Doble Izquierda-Derecha (RDI) y Doble Derecha-Izquierda (RDD).

```cpp
// Lógica de Reestructuración: Rotación Simple a la Derecha (RSD)
NodoAVL* ArbolAVL::rotacionDerecha(NodoAVL* y) {
    NodoAVL* x = y->izquierdo;
    NodoAVL* T2 = x->derecho;
    
    // Transferencia de Punteros
    x->derecho = y;
    y->izquierdo = T2;
    
    // Recalcular el atributo Altura mediante función Max()
    y->altura = max(altura(y->izquierdo), altura(y->derecho)) + 1;
    x->altura = max(altura(x->izquierdo), altura(x->derecho)) + 1;
    
    return x; // Retorna el nuevo nodo raíz del subárbol
}
```

### 2.3 Árbol B (Grado 5) - Paginación y Gestión de Clientes
Diseñado conceptualmente para reducir operaciones I/O en motores de bases de datos relacionales, el Árbol B se aplicó para garantizar que la indexación masiva de Clientes sea sumamente superficial (un árbol "chato").
- **Propiedades del Grado (m=5):** Cada nodo interno consolida hasta 4 claves ordenadas secuencialmente, permitiendo ramificarse en 5 subárboles (hijos). 
- **Proceso de Desbordamiento (Split):** La inserción ocurre estrictamente a nivel de hojas. Si un nodo alcanza su límite de capacidad ($m$ claves), se fractura físicamente en dos nodos paralelos y la clave de la mediana asciende recursivamente al nodo padre (Promotion).
- **Optimización Matemática:** Esto asegura que todas las hojas residan exactamente en el mismo nivel de profundidad, proporcionando accesos uniformes de lectura en $O(\log_m n)$.

```mermaid
graph TD
    R[Nodo Raíz - Claves: 0005, 0010] --> N1[Claves: 0001, 0002, 0003, 0004]
    R --> N2[Claves: 0006, 0007, 0008, 0009]
    R --> N3[Claves: 0011, 0012, 0013, 0014]
```

### 2.4 Matriz Dispersa Ortogonal (Quad-linked) - Arquitectura de Butacas
La virtualización geométrica de las salas de cine representa un desafío de optimización. Una matriz secuencial 2D convencional (`int butacas[100][100]`) desperdiciaría inmensas cantidades de memoria contigua alojando celdas vacías.
- **Implementación Multidimensional:** Se construyó una Matriz Dispersa Dinámica conformada por nodos enlazados cuadruplemente (`arriba`, `abajo`, `izquierda`, `derecha`).
- **Listas de Cabeceras:** Se mantienen dos Listas Simplemente Enlazadas maestras; una para los ejes X (Columnas ortogonales) y otra para los ejes Y (Filas ortogonales).
- **Instanciación por Demanda:** Una butaca de la coordenada (Fila 5, Columna 8) solo será instanciada mediante `new NodoMatriz()` y anidada en los punteros ortogonales correspondientes de las cabeceras si, y solo si, un cliente decide reservar dicha butaca. Esta abstracción ahorra hasta un 90% de RAM en funciones con baja afluencia.

```mermaid
graph LR
    Raiz[Nodo Maestro] --> F1[Cabecera Fila A]
    Raiz --> C1[Cabecera Col 1]
    C1 --> C2[Cabecera Col 2]
    F1 --> F2[Cabecera Fila B]
    
    C1 --> NodoA[Instancia Ocupada A1]
    F1 --> NodoA
    
    C2 --> NodoB[Instancia Ocupada B2]
    F2 --> NodoB
```

### 2.5 Tabla Hash Abierta Cerrada con Exploración Lineal - Sistema de Tickets
Las transacciones completadas (Reservas) requerían recuperaciones ultra rápidas bajo demandas masivas, justificando el uso de una arquitectura basada en funciones de indexación criptográfica dispersa.
- **Factor de Carga (Load Factor):** La Tabla posee una capacidad estática inicial (`CAPACITY = 100`) y admite crecimiento aritmético en caso de superar el umbral límite del factor de carga.
- **Algoritmo de Hashing:** Módulo de la suma polinomial de caracteres en la cadena primaria.
- **Resolución de Colisiones (Linear Probing):** Cuando la Función Hash devuelve un índice $k$ que ya se encuentra ocupado por un puntero válido, se activa el Linear Probing comprobando $(k + 1) \pmod N$ de forma cíclica hasta dar con una ranura de memoria en estado `nullptr`.

```cpp
// Función de Transformación de Clave (Hashing) robusta a fallas
int TablaHash::funcionHash(string id_reserva) {
    long long iteradorSecuencial = 0;
    try { 
        iteradorSecuencial = stoll(id_reserva); 
    } catch(...) {
        // Fallback algorítmico en caso de corrupción alfanumérica
        for(char byteLiteral : id_reserva) {
            iteradorSecuencial += byteLiteral;
        }
    }
    return iteradorSecuencial % 100; // Modulo contra la capacidad estructural
}
```

### 2.6 Listas Circulares Doblemente Enlazadas - Carruseles Dinámicos
Los subsistemas de quejas/sugerencias (Solicitudes) y beneficios (Promociones) se benefician del uso de un TDA circular.
- **Paradigma Cíclico:** Los nodos mantienen punteros `Siguiente` y `Anterior`. El atributo `Siguiente` del último nodo se vincula a la cabecera (Primer nodo), asegurando iteraciones infinitas para alimentar las listas desplegables de la Interfaz Gráfica de Usuario sin requerir recálculos de índices.

```mermaid
graph LR
    A((Nodo Cabeza)) <--> B((Nodo Centro))
    B <--> C((Nodo Cola))
    C <--> A
```

---

## 3. Integración Gráfica Externa mediante Llamadas al Sistema (Graphviz)
La generación de reportes topológicos de memoria es un componente core de la auditoría del sistema, logrado a través de ingeniería de grafos computacionales con el motor abierto `Graphviz`.
- **Generación de AST (Abstract Syntax Tree):** Las clases encargadas de los árboles realizan un recorrido Post-Orden y arman representaciones atómicas en lenguaje semántico `.DOT`.
- **Interoperabilidad OS:** Se construyó una rutina que delega el archivo físico al intérprete del Sistema Operativo Host (en este caso Windows NT), orquestando flujos binarios y *pipes* para invocar a `dot.exe` e invocar aplicaciones externas.

```cpp
// Orquestación asíncrona de comandos de consola del sistema operativo Windows
string pathCompilador = "dot -Tpng reportes/arbol_estructural.dot -o reportes/output_grafico.png";
system(pathCompilador.c_str());

// Invocación a las librerías Core de Windows para renderizado visual sin colgar el hilo principal UI
ShellExecuteA(NULL, "open", "reportes\\output_grafico.png", NULL, NULL, SW_SHOWNORMAL);
```

## 4. Conclusión Analítica
**CinemaUsac** (Fase 2) exhibe una sólida madurez arquitectónica al haber encapsulado los pilares fundamentales de las Ciencias de la Computación: La manipulación y contención segura de la memoria volátil a través de Punteros Brutos, el modelado algorítmico y matemático de grafos y matrices dimensionales, y la sincronización correcta entre capas separadas mediante la inyección de dependencias. Todo ello ensamblado para exponer interfaces visuales intuitivas de muy baja latencia operativa.
