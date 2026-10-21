# Guía Integral de Pruebas y Testeo del Sistema - CinemaUSAC Fase 3

**Curso:** Estructuras de Datos  
**Semestre:** Segundo Semestre 2026  
**Documento:** Protocolo Exhaustivo Paso a Paso para Validación y Captura de Evidencias  
**Carpeta de Capturas:** `EDD_Fase3/documentacion/images/images_3/`

---

## 📋 Resumen del Protocolo de Pruebas

Esta guía detalla la secuencia exacta de operaciones que debes ejecutar en la aplicación para verificar al 100% todos los requerimientos funcionales, técnicos y de la rúbrica oficial de la Fase 3. 

A lo largo del recorrido, se indica el momento exacto en el que debes tomar cada captura de pantalla, con el nombre de archivo correspondiente para guardarlo dentro de `EDD_Fase3/documentacion/images/images_3/`.

### 📂 Archivos de Datos Utilizados en las Pruebas:
1. `EDD_Fase3/documentacion/archivos/peliculas_3.json` (Contiene sedes S001, S002, S003; películas P001, P003; y funciones F001, F002, F003, F010).
2. `EDD_Fase3/documentacion/archivos/clientes.json` (Contiene clientes U087, U014, U102, U003, etc.).

---

## 🧹 Fase 0: Verificación de Entorno Limpio (Estado Cero)

Antes de abrir el programa para iniciar las pruebas:
1. Dirígete a la carpeta de compilación de Qt Creator:  
   `EDD_Fase3/CinemaUsac/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/`
2. Confirma que **NO existan** archivos residuales de ejecuciones previas:
   - Elimina la carpeta `blocks/` (si existe).
   - Elimina `sedes.edd`, `peliculas.edd`, `funciones.edd` (si existen).
   - Elimina cualquier archivo temporal `F00*_funcion.json`.
3. Inicia la aplicación ejecutando el proyecto desde **Qt Creator** (presionando `Ctrl + R` o el botón verde de Play).

---

## 🔐 Fase 1: Acceso Administrativo y Carga Masiva Inicial

### Paso 1.1: Inicio de Sesión de Administrador
* **Acción:**
  1. En la ventana de bienvenida / login, ingresa las credenciales maestras:
     - **Correo:** `AdminCine@gmail.com`
     - **Contraseña:** `admin123Pass`
  2. Haz clic en el botón **"Iniciar Sesión"**.
* **Resultado Esperado:**
  - El sistema valida las credenciales institucionales y se abre la ventana principal del **Panel de Administrador**.
* **📸 Captura de Pantalla:**  
  Toma captura de la pantalla de login con los datos colocados o de la ventana inicial del panel de administrador recién abierta.  
  👉 **Guardar como:** `01_login_admin.png`

---

### Paso 1.2: Carga Masiva de Películas y Sedes (`peliculas_3.json`)
* **Acción:**
  1. En el panel de administrador, localiza y presiona el botón **"Carga Masiva"** (ubicado en el lateral izquierdo, arriba de la tabla de cartelera).
  2. Se abrirá el selector de archivos del sistema operativo. Navega y selecciona el archivo:  
     `EDD_Fase3/documentacion/archivos/peliculas_3.json`
* **Resultado Esperado:**
  - Aparece un mensaje emergente de éxito confirmando la lectura de sedes, películas y funciones.
  - La tabla **"tablaCartelera"** se llena con las películas leídas (`P001` - Avatar 3 y `P003` - Avatar 3).
  - Internamente, se crean los 3 vértices en el Grafo de Sedes (`S001`, `S002`, `S003`).
  - Se vinculan las funciones `F001` (en S001), `F002` (en S002), `F003` (en S002) y `F010` (en S003).
  - Al compartir `P001` entre S001 y S002, se crea la arista `S001 <--> S002` con **peso = 1**.
  - Al compartir `P003` entre S002 y S003, se crea la arista `S002 <--> S003` con **peso = 1**.
* **📸 Captura de Pantalla:**  
  Toma captura del mensaje de éxito y de la tabla de cartelera poblada con las películas.  
  👉 **Guardar como:** `02_carga_masiva_peliculas.png`

---

### Paso 1.3: Carga Masiva de Clientes (`clientes.json`)
* **Acción:**
  1. Presiona el botón **"Cargar Clientes (JSON)"** (junto al botón de Carga Masiva).
  2. En el explorador de archivos, selecciona:  
     `EDD_Fase3/documentacion/archivos/clientes.json`
* **Resultado Esperado:**
  - Aparece un cuadro de diálogo confirmando la inserción masiva de los clientes en el **Árbol B de Orden 5** y sus reservaciones previas en la **Tabla Hash**.
  - En la sección inferior derecha, selecciona en el combo `Inorden` y presiona **"Listar Clientes"**. La tabla de clientes mostrará a Carlos root (`U087`), Sofia Ramirez (`U014`), Diego Morales (`U102`), etc.
* **📸 Captura de Pantalla:**  
  Toma captura del listado de clientes en la tabla tras la carga masiva.  
  👉 **Guardar como:** `03_carga_masiva_clientes.png`

---

## 🗺️ Fase 2: Gestión y Auditoría del Grafo No Dirigido Ponderado (Admin)

### Paso 2.1: Visualización del Grafo de Sedes (Graphviz)
* **Acción:**
  1. En el área inferior de reportes del Administrador, presiona el botón **"Grafo de Sedes"**.
* **Resultado Esperado:**
  - Se compila el script DOT y se abre la ventana emergente del **Visor de Imágenes Graphviz**.
  - Se observan claramente los tres vértices circulares con su información básica:
    - `S001`: CinemaUSAC Zona 10 (Salas: 3, Tel: 1122-3344)
    - `S002`: CinemaUSAC Zona 16 (Salas: 10, Tel: 1122-3355)
    - `S003`: CinemaUSAC Zona 4 (Salas: 5, Tel: 1122-3366)
  - Se aprecian las aristas ponderadas:
    - Arista entre `S001` y `S002` con etiqueta de peso `1`.
    - Arista entre `S002` y `S003` con etiqueta de peso `1`.
    - `S001` y `S003` **NO** tienen conexión directa.
* **📸 Captura de Pantalla:**  
  Captura el visor de imagen mostrando el Grafo de Sedes.  
  👉 **Guardar como:** `04_reporte_grafo_sedes.png`

---

### Paso 2.2: Visualización de la Lista de Adyacencia (Graphviz)
* **Acción:**
  1. Cierra el visor anterior y presiona el botón **"Lista Adyacencia"**.
* **Resultado Esperado:**
  - Se abre el visor con la representación estructural de la lista de adyacencia de cada vértice:
    - El nodo `S001` apunta a su lista que contiene el nodo adyacente `S002` (peso: 1).
    - El nodo `S002` apunta a dos nodos adyacentes: `S001` (peso: 1) y `S003` (peso: 1).
    - El nodo `S003` apunta a su lista que contiene el nodo adyacente `S002` (peso: 1).
* **📸 Captura de Pantalla:**  
  Captura el reporte de la lista de adyacencia.  
  👉 **Guardar como:** `05_reporte_lista_adyacencia.png`

---

### Paso 2.3: Registrar Nueva Sede (Alta de Vértice Aislado)
* **Acción:**
  1. Presiona el botón **"Gestionar Sedes"**.
  2. En el menú desplegable, selecciona **"1. Registrar Nueva Sede"** y pulsa OK.
  3. Ingresa los siguientes valores:
     - **Código de Sede:** `S004`
     - **Nombre:** `CinemaUSAC Roosevelt`
     - **Dirección:** `Calzada Roosevelt Zona 11`
     - **Cantidad de Salas:** `6`
     - **Teléfono:** `2255-9900`
* **Resultado Esperado:**
  - Mensaje de confirmación: *"Sede S004 registrada como nuevo vértice en el Grafo."*
  - La sede ahora existe en memoria como un vértice aislado sin aristas (peso 0 hacia los demás).
* **📸 Captura de Pantalla:**  
  Captura el mensaje emergente de éxito tras registrar la sede S004.  
  👉 **Guardar como:** `06_registro_nueva_sede.png`

---

### Paso 2.4: Crear Conexión (Asignar Función a la Nueva Sede)
* **Acción:**
  1. Presiona el botón **"Agregar Función"**.
  2. Completa los diálogos:
     - **Código de Función:** `F020`
     - **Código de Película:** `P001` *(Avatar 3)*
     - **Seleccionar Sede:** Elige en la lista `S004 - CinemaUSAC Roosevelt`.
     - **Fecha:** Deja la fecha por defecto o `2026-02-25`.
     - **Horario:** `16:00`
     - **Sala:** `Sala 1`
     - **Filas:** `8`
     - **Columnas:** `10`
* **Resultado Esperado:**
  - Mensaje confirmando que la función fue registrada y las aristas del grafo fueron recalculadas.
  - Como `P001` ya se proyectaba en `S001` y `S002`, ahora `S004` comparte catálogo con `S001` (creando arista con peso 1) y con `S002` (creando arista con peso 1).
* **📸 Captura de Pantalla:**  
  Captura el diálogo de selección de sede o el mensaje de confirmación de recálculo de aristas.  
  👉 **Guardar como:** `07_crear_conexion_grafo.png`

---

### Paso 2.5: Reporte del Grafo con la Nueva Conexión
* **Acción:**
  1. Presiona nuevamente el botón **"Grafo de Sedes"**.
* **Resultado Esperado:**
  - En el visor de imagen se observa la integración de `S004` conectado bidireccionalmente con `S001` y `S002`.
* **📸 Captura de Pantalla:**  
  Captura el grafo actualizado con las nuevas aristas de S004.  
  👉 **Guardar como:** `08_grafo_actualizado_conexion.png`

---

### Paso 2.6: Consultar Películas por Sede
* **Acción:**
  1. Presiona el botón **"Películas Sede"**.
  2. En el cuadro de selección, escoge `S002 - CinemaUSAC Zona 16`.
* **Resultado Esperado:**
  - Se abre un cuadro informativo detallando las funciones programadas exclusivamente en dicha sede:
    - `[P001] Avatar 3` | Función: `F002` | Sala: `Sala 3` | Horario: `20:00`
    - `[P003] Avatar 3` | Función: `F003` | Sala: `Sala 1` | Horario: `18:00`
* **📸 Captura de Pantalla:**  
  Captura el cuadro emergente con el desglose de películas de la sede S002.  
  👉 **Guardar como:** `09_peliculas_por_sede.png`

---

### Paso 2.7: Búsqueda de Camino Más Corto (Algoritmo BFS)
* **Acción:**
  1. Presiona el botón **"Ruta BFS"**.
  2. En el primer diálogo (Origen), selecciona: `S001 - CinemaUSAC Zona 10`.
  3. En el segundo diálogo (Destino), selecciona: `S003 - CinemaUSAC Zona 4`.
* **Resultado Esperado:**
  - El algoritmo BFS explora en amplitud la red de conexiones y presenta el camino mínimo por número de saltos:
    - **Ruta calculada:** `S001 -> S002 -> S003` (Distancia: 2 saltos/aristas).
    - Justificación de que no existe conexión directa pero sí puente a través de S002.
* **📸 Captura de Pantalla:**  
  Captura el mensaje con el resultado del recorrido BFS.  
  👉 **Guardar como:** `10_camino_bfs_sedes.png`

---

### Paso 2.8: Ranking de Sedes por Relación / Afinidad
* **Acción:**
  1. Presiona el botón **"Ranking Sedes"**.
* **Resultado Esperado:**
  - Se despliega el listado completo de aristas ordenadas de mayor a menor peso, demostrando el grado de afinidad de catálogo entre pares de sedes (ej. S001-S002, S002-S003, S001-S004, etc.).
* **📸 Captura de Pantalla:**  
  Captura el cuadro de diálogo del Ranking de Sedes.  
  👉 **Guardar como:** `11_ranking_relacion_sedes.png`

---

### Paso 2.9: Editar y Eliminar Sede (Eliminación en Cascada)
* **Acción:**
  1. Presiona el botón **"Gestionar Sedes"** y selecciona **"3. Eliminar Sede"**.
  2. Elige `S004 - CinemaUSAC Roosevelt` y confirma la eliminación.
* **Resultado Esperado:**
  - Mensaje: *"Sede S004 eliminada del grafo con sus funciones en cascada."*
  - Se elimina automáticamente la función `F020` del árbol AVL, se destruyen las aristas incidentes a S004 y el grafo regresa a su estado canónico original (S001, S002, S003).
* **📸 Captura de Pantalla:**  
  Captura la confirmación de eliminación de la sede S004.  
  👉 **Guardar como:** `12_gestion_eliminar_sede.png`

---

## 🎟️ Fase 3: Módulo de Cliente en Taquilla (Búsqueda, Compra y Blockchain)

### Paso 3.1: Inicio de Sesión de Cliente
* **Acción:**
  1. En el panel de administrador, presiona **"Cerrar Sesión"**.
  2. En la pantalla de login, ingresa las credenciales de un cliente existente de `clientes.json`:
     - **Correo:** `carlos.root@gmail.com`
     - **Contraseña:** `12345`
  3. Presiona **"Iniciar Sesión"**.
* **Resultado Esperado:**
  - Se valida el cliente y se abre el **Panel de Cliente**, mostrando la cartelera activa y el catálogo de promociones.
* **📸 Captura de Pantalla:**  
  Captura de la ventana principal del Panel de Cliente recién abierta con el usuario Carlos root.  
  👉 **Guardar como:** `13_login_cliente.png`

---

### Paso 3.2: Exploración de Películas y Ver Sedes Disponibles
* **Acción:**
  1. En la tabla de cartelera del cliente, haz clic sobre la fila de la película **`P001` (Avatar 3)**.
* **Resultado Esperado:**
  - El sistema consulta los vértices del Grafo y despliega el diálogo **"Sedes Disponibles"**, mostrando exactamente las sedes donde dicha cinta tiene funciones programadas:
    - `S001 - CinemaUSAC Zona 10 (Zona 10, Ciudad de Guatemala)`
    - `S002 - CinemaUSAC Zona 16 (Zona 16, Ciudad de Guatemala)`
* **📸 Captura de Pantalla:**  
  Captura el cuadro de diálogo que lista las sedes donde está disponible la película P001.  
  👉 **Guardar como:** `14_cliente_sedes_pelicula.png`

---

### Paso 3.3: Filtrar Funciones por Sede y Cargar Mapa de Asientos
* **Acción:**
  1. En el diálogo anterior, selecciona: `S001 - CinemaUSAC Zona 10` y presiona OK.
  2. En el siguiente diálogo, se muestran las funciones de P001 en S001:
     - `F001 | Sala: Sala 2 | Horario: 17:00 | Fecha: 2026-02-15`
  3. Selecciona dicha función y presiona OK.
* **Resultado Esperado:**
  - Se carga la matriz dispersa correspondiente a la función `F001` (10 filas x 20 columnas) y se dibuja el mapa de butacas en color verde (disponibles).
* **📸 Captura de Pantalla:**  
  Captura del mapa de asientos verde cargado para la función F001 en S001.  
  👉 **Guardar como:** `15_cliente_funciones_sede.png`

---

### Paso 3.4: Consultar Sedes Similares (Recomendación por Afinidad de Cartelera)
* **Acción:**
  1. Presiona el botón **"Sedes Similares"** (ubicado junto a Ver Historial).
* **Resultado Esperado:**
  - El sistema detecta que la sede activa es `S001`. Recorre sus aristas ordenadas por peso y muestra el cuadro de recomendación:
    - *"Sedes con mayor afinidad de cartelera respecto a S001: 1. S002 - CinemaUSAC Zona 16 (Películas compartidas: 1)"*.
* **📸 Captura de Pantalla:**  
  Captura el cuadro informativo de Sedes Similares recomendadas.  
  👉 **Guardar como:** `16_cliente_sedes_similares.png`

---

### Paso 3.5: Compra de Boleto #1 (Encolada en la Blockchain)
* **Acción:**
  1. Presiona el botón **"Reservar Asiento"**.
  2. Responde **"Yes"** para reservar un asiento libre.
  3. Ingresa:
     - **Fila:** `1`
     - **Columna:** `1`
     - **Método de Pago:** Selecciona `Tarjeta` (Tarifa fija Q45.00).
* **Resultado Esperado:**
  - Aparece el mensaje de compra exitosa con:
    - Código de Transacción (ej: `T...`)
    - Código de Reserva (ej: `R_...`)
    - Función `F001`, Asiento `[1][1]`, Monto `Q45.00`, Método `Tarjeta`.
    - Aviso de Blockchain: *(Transacciones acumuladas en memoria: 1/4 para autominado)*.
  - El asiento `[1][1]` en la matriz gráfica se pinta de color rojo (ocupado).
* **📸 Captura de Pantalla:**  
  Captura el mensaje emergente de la primera compra exitosa con el aviso de 1/4 acumulado.  
  👉 **Guardar como:** `17_compra_boleto_1.png`

---

### Paso 3.6: Compras de Boletos #2 y #3 (Acumulación en Cola Temporal)
* **Acción:**
  1. Presiona **"Reservar Asiento"** de nuevo -> Fila `1`, Columna `2`, Método `Efectivo`. (Aviso: 2/4).
  2. Presiona **"Reservar Asiento"** de nuevo -> Fila `1`, Columna `3`, Método `Tarjeta`. (Aviso: 3/4).
* **Resultado Esperado:**
  - Cada compra genera su transacción y reserva, actualizando el mapa de butacas en rojo.
  - La cola temporal en memoria de la Blockchain almacena 3 transacciones en espera.
* **📸 Captura de Pantalla:**  
  Captura el mensaje de la compra 3 indicando *(Transacciones acumuladas en memoria: 3/4 para autominado)*.  
  👉 **Guardar como:** `18_compras_acumuladas_cola.png`

---

### Paso 3.7: Compra de Boleto #4 y Disparo del Autominado de Bloque
* **Acción:**
  1. Presiona **"Reservar Asiento"** para realizar la 4ta compra:
     - **Fila:** `1`
     - **Columna:** `4`
     - **Método de Pago:** `Efectivo`
* **Resultado Esperado:**
  - ¡Al alcanzar 4 transacciones, el sistema ejecuta automáticamente la **Prueba de Trabajo (PoW)**!
  - Itera el NONCE hasta hallar un HASH con prefijo `0000...`.
  - Construye el Árbol de Merkle con las 4 transacciones para calcular el `ROOTMERKLE`.
  - El mensaje de éxito muestra el anuncio especial:  
    `★ ¡AUTOMINADO BLOCKCHAIN ACTIVADO! ★`  
    `Se acumularon 4 transacciones de compra.`  
    `Se ha minado automáticamente el Bloque #0.`  
    `Hash: 0000...`
  - Se crea en disco el archivo: `debug/blocks/block0.json`.
* **📸 Captura de Pantalla:**  
  Captura el mensaje emergente de éxito mostrando la alerta de Autominado del Bloque #0.  
  👉 **Guardar como:** `19_autominado_bloque_exito.png`

---

### Paso 3.8: Consulta del Historial de Compras (Desde la Blockchain)
* **Acción:**
  1. Presiona el botón **"Ver Historial"** en el panel del cliente.
* **Resultado Esperado:**
  - Se abre la ventana con fondo oscuro estilizado mostrando el historial extraído directamente de la Blockchain:
    - Indica el último bloque válido `#0`.
    - Lista las transacciones con su código `T...`, código de reserva, función, asiento, monto `Q45.00`, fecha y estado: `CONFIRMADA E INMUTABLE (Bloque Válido)`.
* **📸 Captura de Pantalla:**  
  Captura la ventana del Historial de Compras desde la Blockchain.  
  👉 **Guardar como:** `20_historial_compras_blockchain.png`

---

### Paso 3.9: Generación y Consulta de Comprobante Oficial de Compra
* **Acción:**
  1. Presiona el botón **"Comprobante Compra"**.
  2. En el cuadro de selección, escoge la primera transacción de la lista (ej: `T... (Bloque #0 - F001)`).
* **Resultado Esperado:**
  - Se despliega el comprobante oficial criptográfico formal con la información completa:
    - Código de Transacción y Código de Reserva.
    - ID Cliente (`U087`), Función, Asiento, Monto Q45.00 y Método de Pago.
    - **Información Criptográfica de Blockchain:**
      - Registrada en: `Bloque #0 [Íntegro/Válido]`
      - Hash del Bloque: `0000...`
      - Integridad: `VÁLIDA (Prueba PoW y Merkle verificadas)`
* **📸 Captura de Pantalla:**  
  Captura el cuadro de diálogo del Comprobante Oficial con los datos criptográficos.  
  👉 **Guardar como:** `21_comprobante_oficial_compra.png`

---

## ⛓️ Fase 4: Auditoría de Blockchain, Merkle y Finanzas (Admin)

### Paso 4.1: Retornar al Administrador y Minado Manual de Bloque
* **Acción:**
  1. En el panel de cliente, presiona **"Cerrar Sesión"**.
  2. Inicia sesión como administrador (`AdminCine@gmail.com` / `admin123Pass`).
  3. Realiza una reserva rápida desde cliente o presiona directamente **"Generar Bloque"**.
  4. Si no hay transacciones pendientes en ese instante, el sistema te preguntará: *"¿Desea generar un bloque de control o esperar transacciones de clientes?"*. Selecciona **"Yes"**.
* **Resultado Esperado:**
  - El sistema itera el NONCE con PoW `0000...`, toma como `PREVIOUSHASH` el hash del Bloque #0 y mina el **Bloque #1**.
  - Mensaje detallando Index 1, Timestamp, Nonce, Root Merkle, Previous Hash y Hash `0000...`.
  - Se guarda como `debug/blocks/block1.json`.
* **📸 Captura de Pantalla:**  
  Captura el mensaje informativo del bloque minado exitosamente.  
  👉 **Guardar como:** `22_minado_manual_bloque.png`

---

### Paso 4.2: Reporte Visual de la Blockchain Completa (Verde / Íntegra)
* **Acción:**
  1. Presiona el botón **"Reporte Blockchain"**.
* **Resultado Esperado:**
  - Se compila y abre el Visor de Imágenes Graphviz.
  - Se muestra la cadena enlazada de bloques (insertados por delante, Bloque 1 -> Bloque 0).
  - Cada bloque exhibe su INDEX, NONCE, TIMESTAMP, ROOTMERKLE, PREVIOUSHASH y HASH abreviado.
  - **Ambos bloques aparecen con fondo verde (`#D4EDDA`, borde `#28A745`)**, demostrando que la auditoría de integridad es 100% válida.
* **📸 Captura de Pantalla:**  
  Captura el reporte visual de Graphviz con los bloques de la Blockchain en color verde.  
  👉 **Guardar como:** `23_reporte_blockchain_valida.png`

---

### Paso 4.3: Generación del Árbol de Merkle de un Bloque Específico
* **Acción:**
  1. Cierra el visor y presiona el botón **"Árbol de Merkle"**.
  2. En el cuadro de entrada, ingresa el índice del bloque que contiene las transacciones: `0`.
* **Resultado Esperado:**
  - Se abre el visor con el árbol binario de Merkle del Bloque #0:
    - En el nivel inferior (hojas) aparecen los hashes individuales `SHA256(DATA)` de cada una de las compras realizadas.
    - En los niveles intermedios, la combinación hash de pares de hijos.
    - En la cúspide (raíz), el nodo con el **ROOT MERKLE**, coincidiendo exactamente con el campo `rootMerkle` del Bloque #0.
* **📸 Captura de Pantalla:**  
  Captura el diagrama jerárquico del Árbol de Merkle en el visor.  
  👉 **Guardar como:** `24_reporte_arbol_merkle.png`

---

### Paso 4.4: Reporte Financiero de Ventas Totales Registradas
* **Acción:**
  1. Cierra el visor y presiona el botón **"Ventas Totales"**.
* **Resultado Esperado:**
  - Se abre una ventana de resumen financiero auditado desde la Blockchain:
    - **Total Boletos Vendidos:** 4
    - **Monto Total Recaudado:** Q180.00
    - Desglose detallado por función (`F001`) y fechas de compra, demostrando que la contabilidad es inalterable.
* **📸 Captura de Pantalla:**  
  Captura la ventana del resumen de Ventas Totales.  
  👉 **Guardar como:** `25_ventas_totales_blockchain.png`

---

## 🚨 Fase 5: Auditoría de Seguridad y Resiliencia ante Fraude (Bloque Rojo)

### Paso 5.1: Alteración Intencional de un Archivo JSON de Bloque
* **Acción:**
  1. Cierra la aplicación CinemaUSAC.
  2. Abre con el Bloc de Notas o editor de texto el archivo del Bloque #0:  
     `EDD_Fase3/CinemaUsac/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/blocks/block0.json`
  3. Modifica maliciosamente un campo dentro del arreglo `data`: cambia el `"monto": 45` por `"monto": 0` o altera el `"id_cliente"`.
  4. Guarda el archivo modificado y cierra el editor.
* **Resultado Esperado:**
  - El contenido de la data ya no coincide con el `rootMerkle` original ni con el `hash` del encabezado del bloque.
* **📸 Captura de Pantalla:**  
  Captura el editor de texto mostrando la línea alterada en el archivo `block0.json`.  
  👉 **Guardar como:** `26_alteracion_json_bloque.png`

---

### Paso 5.2: Reinicio y Detección Automática (Bloque Comprometido en Rojo)
* **Acción:**
  1. Vuelve a iniciar la aplicación en Qt Creator (`Ctrl + R`).
  2. Inicia sesión como administrador (`AdminCine@gmail.com` / `admin123Pass`).
  3. Presiona el botón **"Reporte Blockchain"**.
* **Resultado Esperado:**
  - ¡El algoritmo criptográfico de auditoría detecta la alteración de inmediato!
  - Al recalcular el Merkle Root y el SHA-256 del bloque alterado, la firma no coincide.
  - En la gráfica de Graphviz, **el Bloque #0 aparece pintado de color ROJO (`#F8D7DA`, borde `#DC3545`, texto "¡ALTERADO/COMPROMETIDO!")**.
  - Los bloques posteriores también se invalidan por ruptura de la cadena criptográfica.
* **📸 Captura de Pantalla:**  
  Captura el reporte de la Blockchain en Graphviz mostrando el bloque en color rojo.  
  👉 **Guardar como:** `27_reporte_blockchain_rojo_alterado.png`

---

### Paso 5.3: Verificación de Reconstrucción Parcial de la Tabla Hash
* **Acción:**
  1. En el panel de administrador, selecciona a un cliente en la tabla y presiona **"Ver Reservas"**.
* **Resultado Esperado:**
  - El sistema demuestra apego estricto a las especificaciones: únicamente cargó y reconstruyó en memoria las transacciones hasta el último bloque no manipulado. Cualquier dato fraudulento fue rechazado.
* **📸 Captura de Pantalla:**  
  Captura de la verificación o cuadro de diálogo que demuestra la protección de integridad.  
  👉 **Guardar como:** `28_auditoria_seguridad_resumen.png`

---

### Paso 5.4: Limpieza y Restauración para la Prueba de Persistencia
* **Acción:**
  1. Cierra el programa.
  2. Para evitar que el archivo corrupto afecte la siguiente prueba de persistencia, elimina el archivo `block0.json` alterado de `debug/blocks/` o restaura el valor original de Q45.00.

---

## 💾 Fase 6: Persistencia Comprimida LZW (`.edd`) y Restauración en RAM

### Paso 6.1: Generación Automática de Archivos Comprimidos al Salir
* **Acción:**
  1. Inicia la aplicación, ingresa como Admin, agrega una película o sede de prueba (ej. `S005 - CinemaUSAC Miraflores`).
  2. Cierra la aplicación normalmente (haciendo clic en la 'X' de la ventana o en Cerrar Sesión).
  3. Abre el explorador de archivos en la carpeta de ejecución:  
     `EDD_Fase3/CinemaUsac/build/Desktop_Qt_6_11_2_MinGW_64_bit_Debug/debug/`
* **Resultado Esperado:**
  - El sistema ejecutó en memoria la serialización de cada estructura (Grafo, BST de Películas y AVL de Funciones), la entregó al compresor LZW y generó directamente:
    - `sedes.edd`
    - `peliculas.edd`
    - `funciones.edd`
    - `clientes.json` (persistencia automática de clientes y hash de reservas)
  - Ningún archivo intermedio JSON/XML fue creado para las sedes, películas o funciones.
* **📸 Captura de Pantalla:**  
  Captura del explorador de archivos de Windows mostrando los archivos `sedes.edd`, `peliculas.edd` y `funciones.edd` generados con sus tamaños en bytes.  
  👉 **Guardar como:** `29_archivos_edd_generados.png`

---

### Paso 6.2: Restauración Automática por Descompresión LZW en Nueva Ejecución
* **Acción:**
  1. Inicia nuevamente la aplicación desde Qt Creator (`Ctrl + R`).
  2. **¡NO realices ninguna Carga Masiva de JSON!**
  3. Ingresa como Administrador (`AdminCine@gmail.com` / `admin123Pass`).
* **Resultado Esperado:**
  - Al arrancar, el sistema detecta la presencia de los tres archivos `.edd`.
  - Ejecuta la descompresión LZW directamente en RAM y reconstruye el Grafo de Sedes, el Árbol BST de Cartelera y el Árbol AVL de Funciones.
  - La tabla de cartelera se encuentra completamente poblada con todas las películas y sedes (incluyendo la agregada antes de cerrar).
  - Presiona el botón **"Grafo de Sedes"** y confirma que el grafo está intacto sin haber tocado ningún archivo JSON.
* **📸 Captura de Pantalla:**  
  Captura de la cartelera del administrador y del Grafo de Sedes restaurados automáticamente por LZW desde los archivos `.edd`.  
  👉 **Guardar como:** `30_restauracion_automatica_lzw.png`

---

## 📊 Tabla Resumen de Capturas para el Manual de Usuario

Al finalizar el testeo, la carpeta `EDD_Fase3/documentacion/images/images_3/` deberá contener las siguientes 30 capturas:

| # | Nombre de Archivo | Descripción de la Evidencia |
|---|-------------------|-----------------------------|
| 01 | `01_login_admin.png` | Pantalla de inicio de sesión de Administrador |
| 02 | `02_carga_masiva_peliculas.png` | Carga masiva de `peliculas_3.json` y tabla poblada |
| 03 | `03_carga_masiva_clientes.png` | Carga masiva de `clientes.json` y listado en Árbol B |
| 04 | `04_reporte_grafo_sedes.png` | Reporte Graphviz del Grafo No Dirigido de Sedes |
| 05 | `05_reporte_lista_adyacencia.png` | Reporte Graphviz de la Lista de Adyacencia del Grafo |
| 06 | `06_registro_nueva_sede.png` | Registro de nueva sede (vértice S004) |
| 07 | `07_crear_conexion_grafo.png` | Creación de función F020 y recálculo de aristas |
| 08 | `08_grafo_actualizado_conexion.png` | Grafo Graphviz actualizado con la nueva conexión |
| 09 | `09_peliculas_por_sede.png` | Consulta de películas y funciones por sede (S002) |
| 10 | `10_camino_bfs_sedes.png` | Recorrido BFS del camino más corto entre sedes |
| 11 | `11_ranking_relacion_sedes.png` | Ranking de afinidad de cartelera entre sedes |
| 12 | `12_gestion_eliminar_sede.png` | Eliminación de sede con cascada de funciones |
| 13 | `13_login_cliente.png` | Pantalla principal de usuario cliente logueado |
| 14 | `14_cliente_sedes_pelicula.png` | Desglose de sedes donde se proyecta una película |
| 15 | `15_cliente_funciones_sede.png` | Funciones filtradas por sede y mapa de asientos verde |
| 16 | `16_cliente_sedes_similares.png` | Recomendación de sedes similares por afinidad |
| 17 | `17_compra_boleto_1.png` | Primera compra de boleto encolada en Blockchain |
| 18 | `18_compras_acumuladas_cola.png` | Compras acumuladas (3/4) en la cola temporal |
| 19 | `19_autominado_bloque_exito.png` | Alerta de Autominado al alcanzar 4 transacciones |
| 20 | `20_historial_compras_blockchain.png` | Historial de compras consultado desde la Blockchain |
| 21 | `21_comprobante_oficial_compra.png` | Comprobante oficial con bloque, hash e integridad |
| 22 | `22_minado_manual_bloque.png` | Minado manual de bloque por el administrador |
| 23 | `23_reporte_blockchain_valida.png` | Reporte Graphviz de la Blockchain con bloques verdes |
| 24 | `24_reporte_arbol_merkle.png` | Reporte Graphviz del Árbol de Merkle del bloque |
| 25 | `25_ventas_totales_blockchain.png` | Reporte financiero de ventas totales recaudadas |
| 26 | `26_alteracion_json_bloque.png` | Modificación manual del archivo JSON de un bloque |
| 27 | `27_reporte_blockchain_rojo_alterado.png` | Reporte Graphviz con bloque en ROJO por fraude |
| 28 | `28_auditoria_seguridad_resumen.png` | Demostración de protección criptográfica de datos |
| 29 | `29_archivos_edd_generados.png` | Archivos comprimidos `.edd` en el explorador |
| 30 | `30_restauracion_automatica_lzw.png` | Restauración del estado en RAM mediante LZW al iniciar |

---
*Fin del Protocolo de Pruebas. Al completar estos pasos, el sistema quedará validado y listo para la calificación.*
