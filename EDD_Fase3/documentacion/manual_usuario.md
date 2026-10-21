# Manual de Usuario - CinemaUSAC (Fase 3)

**Universidad de San Carlos de Guatemala**  
**Facultad de Ingeniería - Escuela de Ciencias y Sistemas**  
**Estructuras de Datos - Segundo Semestre 2026**  
**Sistema de Gestión Cinematográfica CinemaUSAC**

---

## 📑 Tabla de Contenidos
1. [Introducción y Visión General del Sistema](#1-introducción-y-visión-general-del-sistema)
2. [Control de Acceso y Roles del Sistema](#2-control-de-acceso-y-roles-del-sistema)
3. [Panel de Administrador](#3-panel-de-administrador)
   - [3.1 Carga Masiva de Datos](#31-carga-masiva-de-datos)
   - [3.2 Gestión del Grafo No Dirigido Ponderado de Sedes](#32-gestión-del-grafo-no-dirigido-ponderado-de-sedes)
   - [3.3 Creación de Conexiones y Funciones](#33-creación-de-conexiones-y-funciones)
   - [3.4 Consultas Avanzadas del Grafo (BFS y Ranking)](#34-consultas-avanzadas-del-grafo-bfs-y-ranking)
   - [3.5 Gestión de Blockchain y Minado de Bloques](#35-gestión-de-blockchain-y-minado-de-bloques)
   - [3.6 Reportería Visual Especializada (Graphviz)](#36-reportería-visual-especializada-graphviz)
4. [Panel de Cliente en Taquilla](#4-panel-de-cliente-en-taquilla)
   - [4.1 Exploración Dinámica de Cartelera](#41-exploración-dinámica-de-cartelera)
   - [4.2 Consulta de Sedes y Filtrado de Funciones](#42-consulta-de-sedes-y-filtrado-de-funciones)
   - [4.3 Recomendación de Sedes Similares](#43-recomendación-de-sedes-similares)
   - [4.4 Selección de Butacas y Compra de Boletos](#44-selección-de-butacas-y-compra-de-boletos)
   - [4.5 Historial de Compras desde la Blockchain](#45-historial-de-compras-desde-la-blockchain)
   - [4.6 Emisión de Comprobante Oficial Criptográfico](#46-emisión-de-comprobante-oficial-criptográfico)
5. [Seguridad, Criptografía y Auditoría](#5-seguridad-criptografía-y-auditoría)
   - [5.1 Cadena de Bloques y Prueba de Trabajo (PoW)](#51-cadena-de-bloques-y-prueba-de-trabajo-pow)
   - [5.2 Árbol de Merkle por Bloque](#52-árbol-de-merkle-por-bloque)
   - [5.3 Detección de Bloques Comprometidos (Auditoría Rojo/Verde)](#53-detección-de-bloques-comprometidos-auditoría-rojoverde)
   - [5.4 Reconstrucción Autónoma de la Tabla Hash de Reservas](#54-reconstrucción-autónoma-de-la-tabla-hash-de-reservas)
6. [Persistencia Comprimida con Algoritmo LZW](#6-persistencia-comprimida-con-algoritmo-lzw)
   - [6.1 Serialización Directa de Memoria a Archivos `.edd`](#61-serialización-directa-de-memoria-a-archivos-edd)
   - [6.2 Restauración Automática de Estado en el Arranque](#62-restauración-automática-de-estado-en-el-arranque)

---

## 1. Introducción y Visión General del Sistema

**CinemaUSAC** es una plataforma integral de grado corporativo desarrollada en C++ sobre el framework Qt, concebida para satisfacer simultáneamente las exigencias operativas y analíticas de la administración de cadenas de cines, así como brindar una experiencia ágil y transparente al cliente final.

En esta **Fase 3**, el sistema incorpora tecnologías y estructuras de datos de última generación:
- **Grafo No Dirigido Ponderado:** Modela las sedes del cine como vértices y establece aristas ponderadas por el número de películas compartidas en cartelera, habilitando algoritmos de búsqueda en amplitud (BFS) y recomendaciones por afinidad.
- **Blockchain con Proof of Work (PoW) y Árboles de Merkle:** Garantiza la inmutabilidad absoluta de las compras de boletos, sellando cada lote con dificultad computacional (`0000...`) y permitiendo auditar visualmente cualquier alteración fraudulenta.
- **Persistencia Comprimida LZW:** Serializa el estado de las estructuras en memoria directamente a archivos binarios `.edd` (`sedes.edd`, `peliculas.edd`, `funciones.edd`), eliminando la dependencia de archivos de texto externos y asegurando la reconstrucción íntegra del sistema al iniciar.

---

## 2. Control de Acceso y Roles del Sistema

El acceso a la plataforma está protegido mediante autenticación centralizada:

![Pantalla de Login](./images/images_3/01_login_admin.png)

### 2.1 Rol Administrador Institucional
- **Correo Electrónico:** `AdminCine@gmail.com`
- **Contraseña:** `admin123Pass`
- **Privilegios:** Control total sobre cargas masivas, altas/bajas de sedes, creación y edición de funciones, generación de bloques de la blockchain, auditoría criptográfica y generación de reportes Graphviz.

### 2.2 Rol Cliente de Taquilla
- **Credenciales:** Cualquier usuario registrado en la base de datos de clientes (ej. `carlos.root@gmail.com` con contraseña `12345`).
- **Privilegios:** Consulta de cartelera filtrada por sedes, recomendación de sedes similares, selección de asientos interactiva, pago de boletos, consulta de historial persistido en la blockchain y generación de comprobantes criptográficos.

---

## 3. Panel de Administrador

El panel de administrador centraliza el control de mando operativo y analítico del cine.

### 3.1 Carga Masiva de Datos

Para inicializar o alimentar el sistema con información externa:
1. **Películas, Sedes y Funciones:** Haz clic en **"Carga Masiva"** y selecciona el archivo `peliculas_3.json`. El sistema poblará el Árbol Binario de Búsqueda (BST) de cartelera, registrará los vértices del Grafo de Sedes y creará las conexiones iniciales.

![Carga Masiva de Películas y Sedes](./images/images_3/02_carga_masiva_peliculas.png)

2. **Base de Datos de Clientes:** Haz clic en **"Cargar Clientes (JSON)"** y selecciona `clientes.json`. Los clientes se insertan en el Árbol B de Orden 5 y sus reservaciones se indexan en la Tabla Hash con direccionamiento abierto.

![Carga Masiva de Clientes](./images/images_3/03_carga_masiva_clientes.png)

---

### 3.2 Gestión del Grafo No Dirigido Ponderado de Sedes

Las sedes de CinemaUSAC están organizadas como una red topológica donde la cercanía comercial depende de las películas que comparten.

#### Visualización del Grafo
Al presionar **"Grafo de Sedes"**, se despliega el visor con la topología de la red:

![Reporte de Grafo de Sedes](./images/images_3/04_reporte_grafo_sedes.png)

Cada vértice circular muestra el código, nombre, salas y teléfono de la sede. Las aristas exhiben el peso numérico que representa la cantidad de películas distintas que ambas sedes proyectan en común.

#### Visualización de la Lista de Adyacencia
Al presionar **"Lista Adyacencia"**, se obtiene la representación en memoria tipo lista enlazada:

![Reporte de Lista de Adyacencia](./images/images_3/05_reporte_lista_adyacencia.png)

#### Registrar una Nueva Sede
1. Pulsa **"Gestionar Sedes"** -> **"1. Registrar Nueva Sede"**.
2. Ingresa código (ej. `S004`), nombre, dirección, salas y teléfono.
3. La sede se inserta como un nuevo vértice sin aristas activas.

![Registro de Nueva Sede](./images/images_3/06_registro_nueva_sede.png)

---

### 3.3 Creación de Conexiones y Funciones

El grafo de sedes modifica su estructura de aristas y pesos exclusivamente a través de la programación de funciones:

1. Haz clic en **"Agregar Función"**.
2. Ingresa código de función (ej. `F020`), código de película existente (`P001`) y **selecciona obligatoriamente la sede** en la lista desplegable.
3. Define horario, sala y dimensiones de butacas.
4. Al guardar, el sistema recalcula la intersección de películas entre esa sede y todas las demás:

![Creación de Conexión en el Grafo](./images/images_3/07_crear_conexion_grafo.png)

Al volver a consultar el grafo, se visualiza la integración de las nuevas aristas ponderadas:

![Grafo Actualizado con Nuevas Aristas](./images/images_3/08_grafo_actualizado_conexion.png)

---

### 3.4 Consultas Avanzadas del Grafo (BFS y Ranking)

#### Películas por Sede
Permite consultar el catálogo exclusivo de una sede particular presionando **"Películas Sede"**:

![Consulta de Películas por Sede](./images/images_3/09_peliculas_por_sede.png)

#### Camino Más Corto (Algoritmo BFS)
Permite hallar la ruta con el menor número de transferencias o sedes intermedias en la red de cartelera compartida:
1. Presiona **"Ruta BFS"**.
2. Selecciona la sede origen (ej. `S001`) y la sede destino (ej. `S003`).
3. El algoritmo BFS realiza una exploración por niveles y devuelve la ruta óptima en número de saltos:

![Búsqueda de Camino Más Corto BFS](./images/images_3/10_camino_bfs_sedes.png)

#### Ranking de Sedes con Mayor Relación
Permite conocer qué sedes poseen catálogos más parecidos ordenando todas las aristas de mayor a menor peso:

![Ranking de Relación entre Sedes](./images/images_3/11_ranking_relacion_sedes.png)

#### Modificación y Eliminación de Sedes
Al eliminar una sede mediante **"Gestionar Sedes"** -> **"3. Eliminar Sede"**, el sistema realiza una **eliminación en cascada**: borra sus aristas incidentes, sus funciones en el árbol AVL y los archivos de asientos asociados, recalculando la topología de la red:

![Eliminación de Sede en Cascada](./images/images_3/12_gestion_eliminar_sede.png)

---

### 3.5 Gestión de Blockchain y Minado de Bloques

CinemaUSAC protege las transacciones financieras en una cadena de bloques inmutable:

#### Minado Manual de Bloque
El administrador puede sellar un bloque en cualquier momento pulsando **"Generar Bloque"**. El sistema toma las transacciones encoladas, calcula el Árbol de Merkle, extrae el hash del bloque previo e itera el Nonce bajo la regla de 4 ceros (`0000...`):

![Minado Manual de Bloque](./images/images_3/22_minado_manual_bloque.png)

#### Reporte de Ventas Totales en Blockchain
Al presionar **"Ventas Totales"**, el sistema audita el campo `DATA` del último bloque válido de la cadena, generando un balance financiero de boletos vendidos y dinero recaudado:

![Reporte de Ventas Totales](./images/images_3/25_ventas_totales_blockchain.png)

---

### 3.6 Reportería Visual Especializada (Graphviz)

El administrador cuenta con acceso al visor gráfico integrado para examinar:
- **Blockchain Completa:** Representación de bloques enlazados con estado de integridad en color verde:
  
  ![Reporte Visual de Blockchain](./images/images_3/23_reporte_blockchain_valida.png)

- **Árbol de Merkle:** Inspección criptográfica de la jerarquía hash de cualquier bloque:
  
  ![Reporte del Árbol de Merkle](./images/images_3/24_reporte_arbol_merkle.png)

---

## 4. Panel de Cliente en Taquilla

Diseñado para proporcionar una experiencia fluida, rápida e intuitiva al usuario común.

![Panel de Cliente](./images/images_3/13_login_cliente.png)

### 4.1 Exploración Dinámica de Cartelera
La cartelera incluye un filtro reactivo: al comenzar a escribir en el campo superior, las filas de la tabla se filtran automáticamente en tiempo real.

### 4.2 Consulta de Sedes y Filtrado de Funciones
Al hacer clic sobre cualquier película en cartelera:
1. Se abre el diálogo **"Sedes Disponibles"**, informando en qué complejos del cine se exhibe la película:
   
   ![Sedes donde se proyecta la película](./images/images_3/14_cliente_sedes_pelicula.png)

2. Al seleccionar la sede deseada, el sistema lista únicamente las funciones y horarios de esa sede puntual:
   
   ![Funciones filtradas por sede](./images/images_3/15_cliente_funciones_sede.png)

3. Se carga la sala interactiva mostrando las butacas disponibles (color verde).

---

### 4.3 Recomendación de Sedes Similares
Si una función está agotada o el cliente desea explorar alternativas, el botón **"Sedes Similares"** consulta el grafo y recomienda las sedes adyacentes que comparten mayor cantidad de cartelera:

![Recomendación de Sedes Similares](./images/images_3/16_cliente_sedes_similares.png)

---

### 4.4 Selección de Butacas y Compra de Boletos

1. Presiona **"Reservar Asiento"**.
2. Indica la fila y la columna deseada en la matriz.
3. Selecciona el método de pago (`Tarjeta` o `Efectivo`). El sistema maneja una tarifa fija de **Q45.00**:
   
   ![Confirmación de Compra y Encolamiento](./images/images_3/17_compra_boleto_1.png)

4. El asiento se pinta inmediatamente de rojo (ocupado).
5. La transacción se encola en la cola temporal de memoria de la Blockchain:
   
   ![Acumulación de Compras en Cola](./images/images_3/18_compras_acumuladas_cola.png)

6. **Autominado:** Al alcanzar la cuarta transacción acumulada, el sistema dispara automáticamente el proceso de minado PoW y genera el nuevo bloque en disco:
   
   ![Alerta de Autominado de Bloque](./images/images_3/19_autominado_bloque_exito.png)

---

### 4.5 Historial de Compras desde la Blockchain
Al presionar **"Ver Historial"**, el cliente visualiza sus compras consultadas directamente de la cadena de bloques, garantizando que el registro persista entre sesiones:

![Historial de Compras desde Blockchain](./images/images_3/20_historial_compras_blockchain.png)

---

### 4.6 Emisión de Comprobante Oficial Criptográfico
Al presionar **"Comprobante Compra"**, el usuario selecciona o ingresa su código de transacción para obtener una boleta oficial respaldada por la Blockchain:

![Comprobante Oficial de Compra](./images/images_3/21_comprobante_oficial_compra.png)

El comprobante acredita el índice del bloque donde está sellada la compra, el hash criptográfico del bloque y la verificación de integridad.

---

## 5. Seguridad, Criptografía y Auditoría

### 5.1 Cadena de Bloques y Prueba de Trabajo (PoW)
Cada bloque de la cadena contiene:
- `INDEX`: Posición secuencial en la cadena.
- `TIMESTAMP`: Marca de tiempo formateada (`DD-MM-AAAA::HH:MM:SS`).
- `NONCE`: Contador numérico resuelto para cumplir el PoW.
- `DATA`: Arreglo estructurado de transacciones financieras.
- `ROOTMERKLE`: Raíz criptográfica del árbol de transacciones.
- `PREVIOUSHASH`: Hash del bloque predecesor (`0000` en génesis).
- `HASH`: Firma SHA-256 del bloque con prefijo obligatorio de cuatro ceros (`0000...`).

### 5.2 Árbol de Merkle por Bloque
Cada transacción en `DATA` se convierte en un nodo hoja con su hash SHA-256. Los nodos se emparejan recursivamente para calcular los nodos intermedios hasta alcanzar el Merkle Root.

### 5.3 Detección de Bloques Comprometidos (Auditoría Rojo/Verde)
Si un usuario malintencionado intenta alterar una transacción en un archivo JSON en disco (por ejemplo modificando el monto o el cliente):

![Alteración Maliciosa de Bloque JSON](./images/images_3/26_alteracion_json_bloque.png)

Al arrancar, el motor criptográfico de auditoría detecta la alteración:
1. El bloque adulterado se colorea en **ROJO** en el reporte de Graphviz (`¡ALTERADO/COMPROMETIDO!`).
2. Los bloques posteriores se marcan como comprometidos debido a la discrepancia de `PREVIOUSHASH`.

![Bloque Rojo Detectado en Reporte de Blockchain](./images/images_3/27_reporte_blockchain_rojo_alterado.png)

### 5.4 Reconstrucción Autónoma de la Tabla Hash de Reservas
Al iniciar la aplicación, el sistema lee los bloques de `blocks/`, valida la firma de cada uno e inserta en la Tabla Hash **únicamente las transacciones correspondientes al último bloque no manipulado**, aislando por completo cualquier registro fraudulento.

![Auditoría de Integridad y Reconstrucción Segura](./images/images_3/28_auditoria_seguridad_resumen.png)

---

## 6. Persistencia Comprimida con Algoritmo LZW

### 6.1 Serialización Directa de Memoria a Archivos `.edd`
Para evitar archivos intermedios innecesarios, al cerrar la aplicación el sistema recorre directamente las estructuras en RAM y las entrega al algoritmo LZW:
- El Grafo de Sedes se comprime en `sedes.edd`.
- El Árbol BST de Cartelera se comprime en `peliculas.edd`.
- El Árbol AVL de Funciones se comprime en `funciones.edd`.
- La base de datos de Clientes y Tabla Hash se preserva en `clientes.json`.

![Archivos Comprimidos EDD Generados](./images/images_3/29_archivos_edd_generados.png)

### 6.2 Restauración Automática de Estado en el Arranque
En cualquier ejecución posterior, el sistema detecta la presencia de los archivos `.edd`, ejecuta la descompresión LZW y reconstruye en milisegundos todo el ecosistema de sedes, películas y funciones sin necesidad de realizar cargas masivas manuales:

![Restauración Automática del Estado mediante LZW](./images/images_3/30_restauracion_automatica_lzw.png)

---
*CinemaUSAC Fase 3 - Documentación Oficial de Usuario.*
