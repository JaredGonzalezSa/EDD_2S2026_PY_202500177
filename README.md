# EDD CinemaUsac

Sistema de escritorio para la gestión y administración de un complejo de cines, desarrollado en **C++** utilizando **Qt Creator**. El proyecto implementa estructuras de datos dinámicas de forma completamente manual para la organización eficiente de la información, acompañado de generación de reportes gráficos en tiempo real mediante **Graphviz**.

## Características Principales

* **Gestión de Cartelera:** Árbol Binario de Búsqueda (BST) para optimizar los tiempos de búsqueda, inserción y recorrido del catálogo de películas.
* **Control de Salas y Asientos:** Matrices Dispersas (Sparse Matrices) ortogonales para representar la ocupación de las butacas, optimizando memoria.
* **Promociones y Beneficios:** Lista Circular Simple que anida Listas Doblemente Enlazadas para administrar combos y descuentos.
* **Atención al Cliente (Solicitudes):** Lista Circular Doblemente Enlazada para gestionar las peticiones de los usuarios.
* **Reportes Visuales:** Generación automática de diagramas `.png` y `.dot` utilizando Graphviz para visualizar el estado de la memoria en tiempo real.
* **Interfaz Gráfica (GUI):** UI interactiva construida con Qt, con separación de paneles para Administrador y Cliente.

## Tecnologías y Herramientas

* **Lenguaje:** C++ (Estándar C++17)
* **Framework UI:** Qt 6 (QtWidgets)
* **IDE:** Qt Creator
* **Reportes:** Graphviz (requerido en el PATH del sistema)

## Requisitos Previos

Para compilar y ejecutar este proyecto, necesitas:

1. **Qt y Qt Creator** (con el compilador MinGW 64-bit o GCC).
2. **Graphviz** instalado en el sistema y configurado en las variables de entorno (`PATH`) para la correcta generación de reportes.

## Instrucciones de Ejecución

1. Clona el repositorio en tu entorno local.
2. Abre **Qt Creator**.
3. Ve a `Archivo` > `Abrir archivo o proyecto...` y selecciona el archivo `CinemaUsac.pro` en la carpeta principal.
4. Selecciona tu **Kit de compilación** (ej. Desktop Qt MinGW 64-bit).
5. Compila y ejecuta el proyecto (`Ctrl + R` o el botón de *Play* verde).
6. **Nota de Carga Masiva:** Puedes probar la funcionalidad de carga utilizando el archivo `archivo_p1.csv` incluido en el repositorio.

## Autor

* **Carlos Alfonzo Jared González Sagastume**
* **Carné:** 202500177
* **Curso:** Estructuras de Datos "A" - USAC