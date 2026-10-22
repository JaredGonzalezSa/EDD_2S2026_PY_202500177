#include "paneladmin.h"
#include "ui_paneladmin.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QStringList>
#include <cstdlib> // Necesario para la función system()
#include <QDateTime> // NUEVO: Para generar el timestamp
#include <QDesktopServices> // Para abrir archivos en Windows
#include <QUrl>             // Para formatear la ruta del archivo
#include <QDialog>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QLabel>
#include <QPixmap>
#include <QTextEdit>
#include "../Modelos/gestorpersistenciaedd.h"
#include "../Estructuras/compresorlzw.h"

PanelAdmin::PanelAdmin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelAdmin)
{
    ui->setupUi(this);

    arbolCartelera = new ArbolBST();
    listaPromos = new ListaPromociones();
    listaSolicitudes = new ListaSolicitudes(); // Inicializamos la lista
    //---------------matriz
    listaSolicitudes = new ListaSolicitudes();
    salaCine = new MatrizDispersa(); // Inicializamos la matriz dispersa

    // ---> Inicializamos Memoria Fase 2 <---
    arbolFunciones = new ArbolAVL();
    arbolClientes = new ArbolB(); 
    tablaReservas = new TablaHash();

    // ---> Inicializamos Memoria Fase 3 <---
    grafoSedes = new GrafoSedes();
    blockchain = new Blockchain();
    blockchain->cargarYAuditarDesdeDisco();
    blockchain->reconstruirTablaHash(tablaReservas);

    // ---> Carga automática de Clientes y Reservas si existen <---
    QString rutaClientes = QCoreApplication::applicationDirPath() + "/clientes.json";
    if (QFile::exists(rutaClientes)) {
        GestorJSON::cargarClientesYReservas(rutaClientes, arbolClientes, tablaReservas, blockchain);
    }

    // ---> Carga automática de Persistencia LZW (.edd) si existen en el directorio <---
    QString appDir = QCoreApplication::applicationDirPath();
    if (GestorPersistenciaEDD::existenArchivosEDD(appDir)) {
        QString repLZW;
        GestorPersistenciaEDD::cargarEstadoCompleto(appDir, grafoSedes, arbolCartelera, arbolFunciones, repLZW);
    }


    // Configuracion estetica de la tabla de la sala (Mapa de Asientos)
    ui->tablaSala->setEditTriggers(QAbstractItemView::NoEditTriggers); // Solo lectura
    ui->tablaSala->horizontalHeader()->setDefaultSectionSize(70); // Asientos cuadrados
    ui->tablaSala->verticalHeader()->setDefaultSectionSize(70);

    // Datos de prueba ("quemados") simulando que clientes ya hicieron peticiones
    listaSolicitudes->registrarSolicitud("Juan Perez", "12345678", "Cumpleaños", "Reserva de sala para 20 ninos", "2026-10-15");
    listaSolicitudes->registrarSolicitud("Ana Lopez", "87654321", "Queja", "Duda sobre el combo familiar", "2026-08-18");

    // Configuramos la tabla
    ui->tablaCartelera->setColumnCount(8);
    QStringList headers = {"CÓDIGO", "TÍTULO", "GÉNERO", "DURACIÓN", "CLASIF", "IDIOMA", "ESTRENO", "FIN"};
    ui->tablaCartelera->setHorizontalHeaderLabels(headers);
    // Permite al usuario arrastrar el ancho de las columnas manualmente
    ui->tablaCartelera->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tablaCartelera->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Llamamos a la funcion para pintar la primera solicitud
    actualizarPanelSolicitudes();
}

PanelAdmin::~PanelAdmin() {
    delete ui;
    delete arbolCartelera;
    delete listaPromos;
    delete listaSolicitudes; // Liberamos memoria
    delete salaCine;


    // ---> Liberamos Memoria Fase 2 <---
    delete arbolFunciones;
    delete arbolClientes;
    delete tablaReservas;

    // ---> Liberamos Memoria Fase 3 <---
    delete grafoSedes;
    delete blockchain;
}

// ==========================================================
// MÓDULO DE CARTELERA (BST)
// ==========================================================

// ==========================================================
// 1. CARGA MASIVA DE PELÍCULAS Y FUNCIONES (JSON)
// ==========================================================
void PanelAdmin::on_btnCargaMasiva_clicked() {
    // Cambiamos el filtro a .json
    QString rutaArchivo = QFileDialog::getOpenFileName(this, "Seleccionar Archivo JSON", "", "JSON Files (*.json)");
    if(!rutaArchivo.isEmpty()) {
        bool exito = GestorJSON::cargarPeliculasYFunciones(rutaArchivo, arbolCartelera, arbolFunciones, grafoSedes);
        
        if (exito) {
            QString msg = "Carga masiva completada exitosamente.\n\n";
            msg += "• Sedes en el Grafo: " + QString::number(grafoSedes->getCantidadSedes()) + "\n";
            msg += "• Películas en Cartelera (BST) actualizadas.\n";
            msg += "• Funciones en Árbol AVL y aristas de catálogo compartidas calculadas.";
            QMessageBox::information(this, "Éxito", msg);
            actualizarTabla(); // Dibuja la cartelera
        } else {
            QMessageBox::critical(this, "Error", "El archivo seleccionado no tiene el formato correcto o no contiene información válida.");
        }
    }
}

// ==========================================================
// 2. CARGA MASIVA DE CLIENTES Y RESERVAS (JSON)
// ==========================================================
void PanelAdmin::on_btnCargaMasivaClientes_clicked() {
    QString rutaArchivo = QFileDialog::getOpenFileName(this, "Seleccionar Archivo JSON", "", "JSON Files (*.json)");
    if(!rutaArchivo.isEmpty()) {
        bool exito = GestorJSON::cargarClientesYReservas(rutaArchivo, arbolClientes, tablaReservas, blockchain);
        
        if (exito) {
            QString msg = "Carga masiva de Clientes y Reservas completada exitosamente.";
            if (blockchain != nullptr) {
                msg += QString("\n\n• Bloques en la Blockchain: %1").arg(blockchain->getTotalBloques());
                if (blockchain->getCantidadPendientes() > 0) {
                    msg += QString("\n• Transacciones en cola (esperando próximo bloque): %1").arg(blockchain->getCantidadPendientes());
                }
            }
            QMessageBox::information(this, "Éxito", msg);
        } else {
            QMessageBox::critical(this, "Error", "El archivo seleccionado no tiene el formato correcto o no contiene clientes.");
        }
    }
}

void PanelAdmin::actualizarTabla() {
    ui->tablaCartelera->setRowCount(0);
    int filaActual = 0;
    inordenTabla(arbolCartelera->raiz, filaActual);
}

// ==========================================================
// MODIFICACIÓN: Alertas de Cartelera
// ==========================================================
void PanelAdmin::inordenTabla(NodoBST* nodo, int& fila) {
    if (nodo != nullptr) {
        inordenTabla(nodo->izquierdo, fila);

        ui->tablaCartelera->insertRow(fila);
        ui->tablaCartelera->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.codigo)));
        ui->tablaCartelera->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.titulo)));
        ui->tablaCartelera->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.genero)));
        ui->tablaCartelera->setItem(fila, 3, new QTableWidgetItem(QString::number(nodo->pelicula.duracion) + " min"));
        ui->tablaCartelera->setItem(fila, 4, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.clasificacion)));
        ui->tablaCartelera->setItem(fila, 5, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.idioma)));
        ui->tablaCartelera->setItem(fila, 6, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_estreno)));
        ui->tablaCartelera->setItem(fila, 7, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_fin)));

        // LÓGICA DE ALERTA: Colorear si faltan menos de 7 días
        QDate fechaFin = QDate::fromString(QString::fromStdString(nodo->pelicula.fecha_fin), "yyyy-MM-dd");
        QDate hoy = QDate::currentDate(); // Toma la fecha del sistema Windows

        if (fechaFin.isValid()) {
            qint64 diasRestantes = hoy.daysTo(fechaFin);
            // Si faltan entre 0 y 7 días, se resalta la fila
            if (diasRestantes >= 0 && diasRestantes <= 7) {
                for(int i = 0; i < 8; i++) {
                    ui->tablaCartelera->item(fila, i)->setBackground(QColor("#B8860B")); // Color Mostaza/Alerta
                    ui->tablaCartelera->item(fila, i)->setForeground(QColor("white"));
                }
            }
        }

        fila++;
        inordenTabla(nodo->derecho, fila);
    }
}

// ==========================================================
// MÓDULO DE PROMOCIONES Y BENEFICIOS
// ==========================================================

void PanelAdmin::on_btnAgregarPromo_clicked() {
    QString cod = QInputDialog::getText(this, "Nueva Promoción", "Código de la Promoción (Ej: Promo_01):");
    if(cod.isEmpty()) return;

    QString nom = QInputDialog::getText(this, "Nueva Promoción", "Nombre (Ej: Martes Locura):");
    QString vig = QInputDialog::getText(this, "Nueva Promoción", "Vigencia:");
    QString dias = QInputDialog::getText(this, "Nueva Promoción", "Días aplicables:");

    Promocion nuevaPromo(cod.toStdString(), nom.toStdString(), vig.toStdString(), dias.toStdString());
    listaPromos->insertar(nuevaPromo);

    actualizarListaPromos();
}

void PanelAdmin::on_btnAgregarBeneficio_clicked() {
    if(ui->listaVisualPromos->currentItem() == nullptr) {
        QMessageBox::warning(this, "Atención", "Debe seleccionar una promoción de la lista primero.");
        return;
    }

    QString textoSeleccionado = ui->listaVisualPromos->currentItem()->text();
    QString codPromo = textoSeleccionado.split(" - ").first();

    QString tipo = QInputDialog::getText(this, "Nuevo Beneficio", "Tipo (Ej: Descuento, Combo):");
    if(tipo.isEmpty()) return;

    QString desc = QInputDialog::getText(this, "Nuevo Beneficio", "Descripción:");
    QString val = QInputDialog::getText(this, "Nuevo Beneficio", "Valor (Ej: 5%, NA):");

    Beneficio nuevoBen(tipo.toStdString(), desc.toStdString(), val.toStdString());
    listaPromos->agregarBeneficioAPromocion(codPromo.toStdString(), nuevoBen);

    QMessageBox::information(this, "Éxito", "Beneficio agregado correctamente.");
    on_listaVisualPromos_itemClicked(ui->listaVisualPromos->currentItem());
}

void PanelAdmin::actualizarListaPromos() {
    ui->listaVisualPromos->clear();

    if(listaPromos->primero == nullptr) return;

    NodoPromocion* aux = listaPromos->primero;
    do {
        QString itemVisual = QString::fromStdString(aux->promocion.codigo + " - " + aux->promocion.nombre);
        ui->listaVisualPromos->addItem(itemVisual);
        aux = aux->siguiente;
    } while (aux != listaPromos->primero);
}

void PanelAdmin::on_listaVisualPromos_itemClicked(QListWidgetItem *item) {
    ui->listaVisualBeneficios->clear();

    QString codPromo = item->text().split(" - ").first();

    NodoPromocion* aux = listaPromos->primero;
    if(aux == nullptr) return;

    do {
        if(aux->promocion.codigo == codPromo.toStdString()) {
            NodoBeneficio* auxBen = aux->promocion.beneficios->primero;
            while(auxBen != nullptr) {
                QString textoBen = QString::fromStdString("[" + auxBen->beneficio.tipo + "] " + auxBen->beneficio.descripcion);
                ui->listaVisualBeneficios->addItem(textoBen);
                auxBen = auxBen->siguiente;
            }
            break;
        }
        aux = aux->siguiente;
    } while (aux != listaPromos->primero);
}

// ==========================================================
// MÓDULO DE SOLICITUDES ESPECIALES
// ==========================================================

void PanelAdmin::actualizarPanelSolicitudes() {
    if (listaSolicitudes->primero == nullptr) {
        ui->lblDetalleSolicitud->setText("No hay solicitudes en el sistema.");
        ui->lblTotalSolicitudes->setText("Pendientes: 0");
        ui->btnAceptarSolicitud->setEnabled(false);
        ui->btnRechazarSolicitud->setEnabled(false);
        return;
    }

    int cantidadPendientes = 0;
    NodoSolicitud* primeraPendiente = nullptr;
    NodoSolicitud* aux = listaSolicitudes->primero;

    // Recorremos la Lista Circular Doblemente Enlazada
    do {
        if (aux->solicitud.estado == "Pendiente") {
            cantidadPendientes++;
            if (primeraPendiente == nullptr) {
                primeraPendiente = aux; // Capturamos solo la primera
            }
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    ui->lblTotalSolicitudes->setText("Pendientes: " + QString::number(cantidadPendientes));

    // Reflejamos en la Interfaz
    if (primeraPendiente != nullptr) {
        QString detalle = "ID Solicitud: " + QString::number(primeraPendiente->solicitud.id) + "\n\n" +
                          "Cliente: " + QString::fromStdString(primeraPendiente->solicitud.nombre) + "\n" +
                          "Teléfono: " + QString::fromStdString(primeraPendiente->solicitud.telefono) + "\n" +
                          "Tipo: " + QString::fromStdString(primeraPendiente->solicitud.tipo) + "\n" +
                          "Descripción: " + QString::fromStdString(primeraPendiente->solicitud.descripcion);

        ui->lblDetalleSolicitud->setText(detalle);
        ui->btnAceptarSolicitud->setEnabled(true);
        ui->btnRechazarSolicitud->setEnabled(true);
    } else {
        ui->lblDetalleSolicitud->setText("Todas las solicitudes han sido procesadas.");
        ui->btnAceptarSolicitud->setEnabled(false);
        ui->btnRechazarSolicitud->setEnabled(false);
    }
}

void PanelAdmin::on_btnAceptarSolicitud_clicked() {
    NodoSolicitud* aux = listaSolicitudes->primero;
    if (aux == nullptr) return;

    do {
        if (aux->solicitud.estado == "Pendiente") {
            aux->solicitud.estado = "Atendida"; // Cambiamos el estado
            QMessageBox::information(this, "Atendida", "La solicitud pasó a estado 'Atendida'.");
            break; // Rompemos para afectar solo a una
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    actualizarPanelSolicitudes(); // Recarga la UI buscando la siguiente
}

void PanelAdmin::on_btnRechazarSolicitud_clicked() {
    NodoSolicitud* aux = listaSolicitudes->primero;
    if (aux == nullptr) return;

    do {
        if (aux->solicitud.estado == "Pendiente") {
            aux->solicitud.estado = "Rechazada"; // Cambiamos el estado
            QMessageBox::information(this, "Rechazada", "La solicitud ha sido rechazada.");
            break;
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    actualizarPanelSolicitudes(); // Recarga la UI buscando la siguiente
}


// ==========================================================
// MÓDULO DE SALA DE CINE (MATRIZ DISPERSA)
// ==========================================================

void PanelAdmin::dibujarMatriz() {
    ui->tablaSala->clear(); // Limpiamos cualquier dibujo anterior

    // Ajustamos el tamaño del Widget al tamaño de la matriz
    ui->tablaSala->setRowCount(salaCine->totalFilas);
    ui->tablaSala->setColumnCount(salaCine->totalColumnas);

    // Ponemos los números 1, 2, 3... en las cabeceras de las filas y columnas
    QStringList headersCol, headersRow;
    for(int i = 1; i <= salaCine->totalColumnas; i++) headersCol << QString::number(i);
    for(int i = 1; i <= salaCine->totalFilas; i++) headersRow << QString::number(i);

    ui->tablaSala->setHorizontalHeaderLabels(headersCol);
    ui->tablaSala->setVerticalHeaderLabels(headersRow);

    // PASO 1: Pintar toda la sala como "Libre" (Verde)
    for(int f = 0; f < salaCine->totalFilas; f++) {
        for(int c = 0; c < salaCine->totalColumnas; c++) {
            QTableWidgetItem *asientoVacio = new QTableWidgetItem("Libre");
            asientoVacio->setBackground(QColor("#4CAF50")); // Verde éxito
            asientoVacio->setForeground(QColor("white")); // Texto blanco
            asientoVacio->setTextAlignment(Qt::AlignCenter);
            ui->tablaSala->setItem(f, c, asientoVacio);
        }
    }

    // PASO 2: Recorrer nuestra Matriz Dispersa y sobreescribir de "Ocupado" (Rojo) los nodos existentes
    if(salaCine->raiz != nullptr) {
        NodoMatriz* auxFila = salaCine->raiz->abajo;
        while(auxFila != nullptr) {
            NodoMatriz* auxCol = auxFila->derecha;
            while(auxCol != nullptr) {
                // NOTA: La matriz dispersa maneja índices 1, 2, 3...
                // Pero el QTableWidget maneja índices 0, 1, 2... por eso restamos 1
                QTableWidgetItem *asientoOcupado = new QTableWidgetItem(QString::fromStdString(auxCol->cliente));
                asientoOcupado->setBackground(QColor("#E50914")); // Rojo Netflix
                asientoOcupado->setForeground(QColor("white"));
                asientoOcupado->setTextAlignment(Qt::AlignCenter);

                ui->tablaSala->setItem(auxFila->fila - 1, auxCol->columna - 1, asientoOcupado);

                auxCol = auxCol->derecha;
            }
            auxFila = auxFila->abajo;
        }
    }
}

// MÓDULO DE PELÍCULAS
void PanelAdmin::on_btnAgregarPelicula_clicked() {
    QString cod = QInputDialog::getText(this, "Agregar", "Código (Ej: P005):");
    if(cod.trimmed().isEmpty()) return; // Si el usuario cancela o deja vacío

    // VALIDACIÓN: Código único
    if (arbolCartelera->buscar(cod.toStdString()) != nullptr) {
        QMessageBox::warning(this, "Error", "El código de película ya existe.");
        return;
    }

    QString tit = QInputDialog::getText(this, "Agregar", "Título:");
    if(tit.trimmed().isEmpty()) return;

    QString gen = QInputDialog::getText(this, "Agregar", "Género:");
    int dur = QInputDialog::getInt(this, "Agregar", "Duración (minutos):", 120, 1, 500);
    if(dur <= 0) return;

    QString clas = QInputDialog::getText(this, "Agregar", "Clasificación (Ej: B15):");
    QString idio = QInputDialog::getText(this, "Agregar", "Idioma:");
    
    QString est = QInputDialog::getText(this, "Agregar", "Fecha Estreno (AAAA-MM-DD):");
    QDate dEst = QDate::fromString(est, "yyyy-MM-dd");
    if(!dEst.isValid()) {
        QMessageBox::warning(this, "Error", "La fecha de estreno no tiene un formato válido (AAAA-MM-DD).");
        return;
    }

    QString fin = QInputDialog::getText(this, "Agregar", "Fecha Fin (AAAA-MM-DD):");
    QDate dFin = QDate::fromString(fin, "yyyy-MM-dd");
    if(!dFin.isValid() || dFin < dEst) {
        QMessageBox::warning(this, "Error", "La fecha de fin es inválida o es menor a la fecha de estreno.");
        return;
    }

    // Instanciamos con todos los datos y lo metemos al BST
    Pelicula p(cod.toStdString(), tit.toStdString(), gen.toStdString(), dur,
               clas.toStdString(), idio.toStdString(), est.toStdString(), fin.toStdString());

    arbolCartelera->insertar(p);
    actualizarTabla();
    
    // PERSISTENCIA
    QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
    GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones);

    QMessageBox::information(this, "Éxito", "Película agregada y guardada en peliculas.json.");
}

void PanelAdmin::on_btnEliminarPelicula_clicked() {
    // 1. Verificar qué fila seleccionó el usuario con el mouse
    int filaSeleccionada = ui->tablaCartelera->currentRow();

    if (filaSeleccionada < 0) {
        QMessageBox::warning(this, "Atención", "Debe hacer clic en una película de la tabla primero.");
        return;
    }

    // 2. Extraer el código exacto de la columna 0 de esa fila
    QString cod = ui->tablaCartelera->item(filaSeleccionada, 0)->text();

    // 3. Confirmación por seguridad
    QMessageBox::StandardButton resp = QMessageBox::question(this, "Confirmar",
                                                             "¿Seguro que desea eliminar la película " + cod + "?",
                                                             QMessageBox::Yes | QMessageBox::No);

    if(resp == QMessageBox::Yes) {
        // 1. Obtener y eliminar todas las funciones asociadas a la película
        QStringList funcionesAEliminar;
        arbolFunciones->obtenerFuncionesPorPelicula(cod.toStdString(), funcionesAEliminar);
        
        for (const QString& fStr : funcionesAEliminar) {
            QString codFuncion = fStr.split(" - ").first();
            NodoAVL* nodoF = arbolFunciones->buscar(codFuncion.toStdString());
            if (nodoF != nullptr) {
                // Eliminar el archivo JSON de la matriz
                QString rutaMatriz = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(nodoF->funcion.archivo_asientos);
                QFile::remove(rutaMatriz); 
                // Eliminar del Árbol AVL
                arbolFunciones->eliminar(codFuncion.toStdString()); 
            }
        }

        // 2. Eliminar la película del Árbol BST
        arbolCartelera->eliminar(cod.toStdString()); 
        actualizarTabla(); 

        // Recalcular relaciones del Grafo de Sedes
        if (grafoSedes != nullptr) {
            grafoSedes->recalcularAristas(arbolFunciones);
        }
        
        // PERSISTENCIA
        QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
        GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);
        
        QMessageBox::information(this, "Éxito", "Película eliminada correctamente.\nSe eliminaron " + QString::number(funcionesAEliminar.size()) + " funciones asociadas.");
    }
}
void PanelAdmin::on_btnCerrarSesion_clicked() {
    guardarPersistenciaLZW();
    emit salirAlLogin(); // Dispara la señal
}

void PanelAdmin::refrescarInterfaz() {
    actualizarTabla(); // Redibuja la cartelera
    dibujarMatriz();   // ¡Redibuja el mapa de asientos buscando los nuevos rojos!
    actualizarPanelSolicitudes(); // Redibuja las solicitudes pendientes
}

// ==========================================================
// MÓDULO DE REPORTES GRAPHVIZ
// ==========================================================

// 1. Función auxiliar para recorrer el árbol y escribir el formato DOT
void PanelAdmin::escribirNodoDOT(NodoBST* nodo, std::ofstream& archivo) {
    if (nodo == nullptr) return;

    // Calcular color según la fecha de fin (Amarillo si faltan <= 7 días)
    QDate fechaFin = QDate::fromString(QString::fromStdString(nodo->pelicula.fecha_fin), "yyyy-MM-dd");
    QDate hoy = QDate::currentDate();
    std::string colorFill = "lightgreen";

    if (fechaFin.isValid() && hoy.daysTo(fechaFin) >= 0 && hoy.daysTo(fechaFin) <= 7) {
        colorFill = "yellow";
    }

    // Dibuja el nodo actual
    archivo << "    \"" << nodo->pelicula.codigo << "\" [shape=box, style=filled, fillcolor=" << colorFill
            << ", label=\"Código: " << nodo->pelicula.codigo
            << "\\nTítulo: " << nodo->pelicula.titulo
            << "\\nDuración: " << nodo->pelicula.duracion << " min"
            << "\\nClasificación: " << nodo->pelicula.clasificacion << "\"];\n";

    // Llamadas recursivas para los hijos
    if (nodo->izquierdo != nullptr) {
        archivo << "    \"" << nodo->pelicula.codigo << "\" -> \"" << nodo->izquierdo->pelicula.codigo << "\";\n";
        escribirNodoDOT(nodo->izquierdo, archivo);
    }
    if (nodo->derecho != nullptr) {
        archivo << "    \"" << nodo->pelicula.codigo << "\" -> \"" << nodo->derecho->pelicula.codigo << "\";\n";
        escribirNodoDOT(nodo->derecho, archivo);
    }
}

// 2. Evento del botón para el Reporte de Cartelera
void PanelAdmin::on_btnReporteCartelera_clicked() {
    if(arbolCartelera->raiz == nullptr) {
        QMessageBox::warning(this, "Aviso", "La cartelera está vacía, no se puede generar el reporte.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");

    QString rutaDOT = rutaBase + "reporte_cartelera_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_cartelera_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph ArbolBST {\n";
        archivo << "    node [fontname=\"Arial\"];\n";
        escribirNodoDOT(arbolCartelera->raiz, archivo);
        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());

        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
        QMessageBox::information(this, "Reporte Generado", "El reporte se guardó exitosamente");
    }
}

// 3. Evento del botón para el Reporte de Solicitudes
void PanelAdmin::on_btnReporteSolicitudes_clicked() {
    if(listaSolicitudes->primero == nullptr) {
        QMessageBox::warning(this, "Aviso", "No hay solicitudes pendientes para graficar.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");

    QString rutaDOT = rutaBase + "reporte_solicitudes_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_solicitudes_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph ListaCDLL {\n";
        archivo << "    rankdir=LR;\n";
        archivo << "    node [shape=circle, style=filled, fillcolor=lightyellow, fontname=\"Arial\"];\n";

        NodoSolicitud* aux = listaSolicitudes->primero;

        // Primera pasada: Crear los nodos
        do {
            archivo << "    \"" << aux->solicitud.id << "\" [label=\"ID: " << aux->solicitud.id
                    << "\\nCliente: " << aux->solicitud.nombre
                    << "\\nTipo: " << aux->solicitud.tipo
                    << "\\nEstado: " << aux->solicitud.estado << "\"];\n";
            aux = aux->siguiente;
        } while (aux != listaSolicitudes->primero);

        // Segunda pasada: Conectar con doble flecha (dir=both)
        aux = listaSolicitudes->primero;
        do {
            archivo << "    \"" << aux->solicitud.id << "\" -> \"" << aux->siguiente->solicitud.id << "\" [dir=both];\n";
            aux = aux->siguiente;
        } while (aux != listaSolicitudes->primero);

        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());
        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
        QMessageBox::information(this, "Reporte Generado", "El reporte de solicitudes se guardó exitosamente");
    }
}
// --- REPORTE 3: LISTA CIRCULAR DE LISTAS (PROMOCIONES Y BENEFICIOS) ---
void PanelAdmin::on_btnReportePromociones_clicked() {
    if(listaPromos->primero == nullptr) {
        QMessageBox::warning(this, "Aviso", "No hay promociones registradas.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_promos_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_promos_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph Promociones {\n";
        archivo << "    node [shape=box, fontname=\"Arial\"];\n";
        archivo << "    nodesep=0.5;\n"; // Espaciado para que no se amontonen

        NodoPromocion* pAux = listaPromos->primero;

        // 1. Forzar a que todas las Promociones estén en la misma línea horizontal
        archivo << "    { rank=same; ";
        do {
            archivo << "\"P_" << pAux->promocion.codigo << "\"; ";
            pAux = pAux->siguiente;
        } while (pAux != listaPromos->primero);
        archivo << "}\n";

        pAux = listaPromos->primero;
        do {
            // Nodo de la Promoción con todos los detalles de la rúbrica
            archivo << "    \"P_" << pAux->promocion.codigo << "\" [style=filled, fillcolor=lightcyan, label=\"["
                    << pAux->promocion.codigo << "] " << pAux->promocion.nombre
                    << "\\nValidez: " << pAux->promocion.vigencia
                    << "\\nDías: " << pAux->promocion.dias << "\"];\n";

            NodoBeneficio* bAux = pAux->promocion.beneficios->primero;
            if (bAux != nullptr) {
                archivo << "    \"P_" << pAux->promocion.codigo << "\" -> \"B_" << pAux->promocion.codigo << "_1\" [style=dashed];\n";

                int bCont = 1;
                while (bAux != nullptr) {
                    // Nodo del Beneficio con todos los detalles
                    archivo << "    \"B_" << pAux->promocion.codigo << "_" << bCont << "\" [style=filled, fillcolor=lightyellow, label=\"Tipo: "
                            << bAux->beneficio.tipo << "\\nDesc: " << bAux->beneficio.descripcion
                            << "\\nValor: " << bAux->beneficio.valor << "\"];\n";

                    if (bAux->siguiente != nullptr) {
                        archivo << "    \"B_" << pAux->promocion.codigo << "_" << bCont << "\" -> \"B_"
                                << pAux->promocion.codigo << "_" << (bCont + 1) << "\" [dir=both];\n";
                    } else {
                        // Nodo Null final
                        archivo << "    \"N_" << pAux->promocion.codigo << "\" [label=\"null\", style=filled, fillcolor=white];\n";
                        archivo << "    \"B_" << pAux->promocion.codigo << "_" << bCont << "\" -> \"N_" << pAux->promocion.codigo << "\" [dir=both];\n";
                    }
                    bAux = bAux->siguiente;
                    bCont++;
                }
            } else {
                archivo << "    \"N_" << pAux->promocion.codigo << "\" [label=\"null\", style=filled, fillcolor=white];\n";
                archivo << "    \"P_" << pAux->promocion.codigo << "\" -> \"N_" << pAux->promocion.codigo << "\" [style=dashed];\n";
            }
            pAux = pAux->siguiente;
        } while (pAux != listaPromos->primero);

        // 2. Conectar la lista circular principal
        pAux = listaPromos->primero;
        do {
            archivo << "    \"P_" << pAux->promocion.codigo << "\" -> \"P_" << pAux->siguiente->promocion.codigo << "\";\n";
            pAux = pAux->siguiente;
        } while(pAux != listaPromos->primero);

        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());
        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
        QMessageBox::information(this, "Reporte Generado", "Reporte de Promociones actualizado.");
    }
}
// --- REPORTE 4: MATRIZ DISPERSA (LÍNEAS 100% RECTAS) ---
void PanelAdmin::on_btnReporteMatriz_clicked() {
    if(salaCine->totalFilas == 0) {
        QMessageBox::warning(this, "Aviso", "No hay ninguna sala configurada.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_matriz_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_matriz_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph MatrizDispersa {\n";

        // MAGIA: 'splines=false' fuerza líneas rectas, desactivando el esquive a 90 grados
        archivo << "    graph [nodesep=0.5, ranksep=0.5, splines=false];\n";
        archivo << "    node [shape=box, fontname=\"Arial\", width=1.5, height=0.5, fixedsize=true];\n";

        // 1. Dibujar Cabeceras
        archivo << "    Raiz [shape=diamond, style=filled, fillcolor=lightgrey, label=\"Función\"];\n";
        for(int c = 1; c <= salaCine->totalColumnas; c++)
            archivo << "    \"C" << c << "\" [style=filled, fillcolor=\"#ffdf66\", label=\"C" << c << "\"];\n";
        for(int f = 1; f <= salaCine->totalFilas; f++)
            archivo << "    \"F" << f << "\" [style=filled, fillcolor=\"#ffdf66\", label=\"F" << f << "\"];\n";

        // 2. Dibujar el Grid Interno
        int ocupados = 0;
        for(int f = 1; f <= salaCine->totalFilas; f++) {
            for(int c = 1; c <= salaCine->totalColumnas; c++) {
                bool estaOcupado = false;
                std::string nombre = "";

                NodoMatriz* auxF = salaCine->buscarFila(f);
                if(auxF != nullptr) {
                    NodoMatriz* auxC = auxF->derecha;
                    while(auxC != nullptr) {
                        if(auxC->columna == c) {
                            estaOcupado = true;
                            nombre = auxC->cliente;
                            ocupados++;
                            break;
                        }
                        auxC = auxC->derecha;
                    }
                }

                if(estaOcupado) {
                    archivo << "    \"A_" << f << "_" << c << "\" [style=filled, fillcolor=\"#ff6666\", label=\"" << nombre << "\"];\n";
                } else {
                    archivo << "    \"A_" << f << "_" << c << "\" [style=dashed, color=gray, fontcolor=transparent, label=\"\"];\n";
                }
            }
        }

        // 3. ANCLAJE POR FILAS
        archivo << "    { rank=same; Raiz; ";
        for(int c = 1; c <= salaCine->totalColumnas; c++) archivo << "\"C" << c << "\"; ";
        archivo << "}\n";

        for(int f = 1; f <= salaCine->totalFilas; f++) {
            archivo << "    { rank=same; \"F" << f << "\"; ";
            for(int c = 1; c <= salaCine->totalColumnas; c++) archivo << "\"A_" << f << "_" << c << "\"; ";
            archivo << "}\n";
        }

        // 4. CADENAS INVISIBLES (Estructura rígida)
        archivo << "    edge [style=invis, weight=1000];\n";

        archivo << "    Raiz -> \"C1\";\n";
        for(int c = 1; c < salaCine->totalColumnas; c++) archivo << "    \"C" << c << "\" -> \"C" << (c+1) << "\";\n";

        archivo << "    Raiz -> \"F1\";\n";
        for(int f = 1; f < salaCine->totalFilas; f++) archivo << "    \"F" << f << "\" -> \"F" << (f+1) << "\";\n";

        for(int f = 1; f <= salaCine->totalFilas; f++) {
            archivo << "    \"F" << f << "\" -> \"A_" << f << "_1\";\n";
            for(int c = 1; c < salaCine->totalColumnas; c++) archivo << "    \"A_" << f << "_" << c << "\" -> \"A_" << f << "_" << (c+1) << "\";\n";
        }

        for(int c = 1; c <= salaCine->totalColumnas; c++) {
            archivo << "    \"C" << c << "\" -> \"A_1_" << c << "\";\n";
            for(int f = 1; f < salaCine->totalFilas; f++) archivo << "    \"A_" << f << "_" << c << "\" -> \"A_" << (f+1) << "_" << c << "\";\n";
        }

        // 5. CONEXIONES REALES (Líneas rectas que atraviesan los vacíos)
        archivo << "    edge [style=solid, weight=0, constraint=false];\n";

        // Cabeceras Verticales
        if (salaCine->totalFilas > 0) archivo << "    Raiz:s -> \"F1\":n [dir=both];\n";
        for(int f = 1; f < salaCine->totalFilas; f++) archivo << "    \"F" << f << "\":s -> \"F" << (f+1) << "\":n [dir=both];\n";

        // Cabeceras Horizontales
        if (salaCine->totalColumnas > 0) archivo << "    Raiz:e -> \"C1\":w [dir=both];\n";
        for(int c = 1; c < salaCine->totalColumnas; c++) archivo << "    \"C" << c << "\":e -> \"C" << (c+1) << "\":w [dir=both];\n";

        // Conexiones Horizontales Internas
        for(int f = 1; f <= salaCine->totalFilas; f++) {
            NodoMatriz* aux = salaCine->buscarFila(f);
            if(aux != nullptr && aux->derecha != nullptr) {
                archivo << "    \"F" << f << "\":e -> \"A_" << f << "_" << aux->derecha->columna << "\":w [dir=both];\n";
                NodoMatriz* actual = aux->derecha;
                while(actual->derecha != nullptr) {
                    archivo << "    \"A_" << f << "_" << actual->columna << "\":e -> \"A_" << f << "_" << actual->derecha->columna << "\":w [dir=both];\n";
                    actual = actual->derecha;
                }
            }
        }

        // Conexiones Verticales Internas
        for(int c = 1; c <= salaCine->totalColumnas; c++) {
            NodoMatriz* aux = salaCine->buscarColumna(c);
            if(aux != nullptr && aux->abajo != nullptr) {
                archivo << "    \"C" << c << "\":s -> \"A_" << aux->abajo->fila << "_" << c << "\":n [dir=both];\n";
                NodoMatriz* actual = aux->abajo;
                while(actual->abajo != nullptr) {
                    archivo << "    \"A_" << actual->fila << "_" << c << "\":s -> \"A_" << actual->abajo->fila << "_" << c << "\":n [dir=both];\n";
                    actual = actual->abajo;
                }
            }
        }

        // 6. Estadísticas Finales
        int libres = (salaCine->totalFilas * salaCine->totalColumnas) - ocupados;
        archivo << "    Stats [shape=none, fixedsize=false, label=\"Asientos Libres: " << libres << "\\nAsientos Ocupados: " << ocupados
                << "\\nTotal Asientos: " << (salaCine->totalFilas * salaCine->totalColumnas) << "\"];\n";

        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());
        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
        QMessageBox::information(this, "Reporte Generado", "Matriz Ortogonal Perfecta Generada.");
    }
}
// ==========================================================
// NUEVOS REPORTES DE FASE 2 (AVL, Árbol B, Tabla Hash)
// ==========================================================

void PanelAdmin::escribirNodoAVL_DOT(NodoAVL* nodo, std::ofstream& archivo) {
    if (nodo == nullptr) return;

    // Colores según la rúbrica (verde programada, roja si ya se realizó - lo simularemos por fecha o usaremos verde genérico por ahora)
    std::string color = "lightgreen"; 
    // Podríamos validar fecha vs hoy para pintar de rojo. Por ahora todas verdes.

    archivo << "    \"" << nodo->funcion.codigo_funcion << "\" [shape=circle, style=filled, fillcolor=" << color
            << ", label=\"" << nodo->funcion.codigo_funcion << "\\n" << nodo->funcion.pelicula << "\\n" << nodo->funcion.horario << "\\n" << nodo->funcion.sala << "\"];\n";

    if (nodo->izquierdo != nullptr) {
        archivo << "    \"" << nodo->funcion.codigo_funcion << "\" -> \"" << nodo->izquierdo->funcion.codigo_funcion << "\";\n";
        escribirNodoAVL_DOT(nodo->izquierdo, archivo);
    }
    if (nodo->derecho != nullptr) {
        archivo << "    \"" << nodo->funcion.codigo_funcion << "\" -> \"" << nodo->derecho->funcion.codigo_funcion << "\";\n";
        escribirNodoAVL_DOT(nodo->derecho, archivo);
    }
}

void PanelAdmin::on_btnReporteFunciones_clicked() {
    if(arbolFunciones->raiz == nullptr) {
        QMessageBox::warning(this, "Aviso", "No hay funciones registradas.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_funciones_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_funciones_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph ArbolAVL {\n";
        archivo << "    node [fontname=\"Arial\"];\n";
        escribirNodoAVL_DOT(arbolFunciones->raiz, archivo);
        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());
        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
    }
}

void PanelAdmin::escribirNodoB_DOT(NodoB* nodo, std::ofstream& archivo) {
    if (nodo == nullptr) return;

    // Identificador único del nodo en memoria para Graphviz
    unsigned long long idNodo = (unsigned long long)nodo;
    
    // Armar el nodo como caja dividida (record. shape=record)
    archivo << "    node" << idNodo << " [shape=record, label=\"";
    
    // Un NodoB de orden 4 tiene máximo 3 claves
    for (int i = 0; i < nodo->n; i++) {
        archivo << "<f" << i << "> " << nodo->claves[i].id << "\\n" << nodo->claves[i].nombre;
        if (i < nodo->n - 1) archivo << " | ";
    }
    archivo << "\"];\n";

    // Si no es hoja, conectar a los hijos
    if (!nodo->hoja) {
        for (int i = 0; i <= nodo->n; i++) {
            if (nodo->hijos[i] != nullptr) {
                unsigned long long idHijo = (unsigned long long)nodo->hijos[i];
                archivo << "    node" << idNodo << ":f" << (i == nodo->n ? i-1 : i) << " -> node" << idHijo << ";\n";
                escribirNodoB_DOT(nodo->hijos[i], archivo);
            }
        }
    }
}

void PanelAdmin::on_btnReporteClientes_clicked() {
    if(arbolClientes->raiz == nullptr || arbolClientes->raiz->n == 0) {
        QMessageBox::warning(this, "Aviso", "No hay clientes registrados.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_clientes_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_clientes_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph ArbolB {\n";
        archivo << "    node [fontname=\"Arial\"];\n";
        escribirNodoB_DOT(arbolClientes->raiz, archivo);
        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());
        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
    }
}

void PanelAdmin::on_btnReporteReservas_clicked() {
    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_reservas_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_reservas_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if(archivo.is_open()) {
        archivo << "digraph TablaHash {\n";
        archivo << "    node [fontname=\"Arial\", shape=box];\n";
        archivo << "    rankdir=LR;\n";

        // Iterar la tabla hash
        for (int i = 0; i < 43; i++) { // 43 es el tamaño de la tabla (quemado en tablahash.cpp asumo, o dinámico)
            if (tablaReservas->tabla[i] != nullptr) {
                // Nodo bucket principal
                archivo << "    Bucket" << i << " [label=\"Bucket " << i << "\", style=filled, fillcolor=orange];\n";
                
                NodoHash* aux = tablaReservas->tabla[i];
                int colision = 0;
                std::string prevNode = "Bucket" + std::to_string(i);

                while (aux != nullptr) {
                    std::string nodeName = "Nodo_" + std::to_string(i) + "_" + std::to_string(colision);
                    archivo << "    " << nodeName << " [label=\"" << aux->reserva.codigo_reserva << "\\n" << aux->reserva.codigo_funcion << "\", style=filled, fillcolor=lightgreen];\n";
                    archivo << "    " << prevNode << " -> " << nodeName << ";\n";
                    
                    prevNode = nodeName;
                    aux = aux->siguiente;
                    colision++;
                }
            }
        }

        archivo << "}\n";
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());
        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
    }
}

// ==========================================================
// REPORTES FASE 3: GRAFO DE SEDES Y LISTA DE ADYACENCIA
// ==========================================================
void PanelAdmin::on_btnReporteGrafoSedes_clicked() {
    if (grafoSedes == nullptr || grafoSedes->getCantidadSedes() == 0) {
        QMessageBox::warning(this, "Aviso", "No hay sedes registradas para graficar el Grafo.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_grafo_sedes_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_grafo_sedes_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if (archivo.is_open()) {
        archivo << grafoSedes->generarDotGrafo();
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());

        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
        QMessageBox::information(this, "Reporte Generado", "El reporte del Grafo de Sedes se guardó exitosamente.");
    }
}

void PanelAdmin::on_btnReporteListaAdyacencia_clicked() {
    if (grafoSedes == nullptr || grafoSedes->getCantidadSedes() == 0) {
        QMessageBox::warning(this, "Aviso", "No hay sedes registradas para graficar la Lista de Adyacencia.");
        return;
    }

    QString rutaBase = QCoreApplication::applicationDirPath() + "/";
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    QString rutaDOT = rutaBase + "reporte_lista_adyacencia_" + timestamp + ".dot";
    QString rutaPNG = rutaBase + "reporte_lista_adyacencia_" + timestamp + ".png";

    std::ofstream archivo(rutaDOT.toStdString());
    if (archivo.is_open()) {
        archivo << grafoSedes->generarDotListaAdyacencia();
        archivo.close();

        QString comando = "dot -Tpng \"" + rutaDOT + "\" -o \"" + rutaPNG + "\"";
        system(comando.toStdString().c_str());

        QDesktopServices::openUrl(QUrl::fromLocalFile(rutaPNG));
        mostrarVisorImagen(rutaPNG);
        QMessageBox::information(this, "Reporte Generado", "El reporte de la Lista de Adyacencia se guardó exitosamente.");
    }
}

// ==========================================================
// FUNCIONALIDADES EXCLUSIVAS DEL GRAFO (ADMINISTRADOR)
// ==========================================================
void PanelAdmin::on_btnGestionSedes_clicked() {
    QStringList opciones = {
        "1. Registrar Nueva Sede",
        "2. Editar Sede",
        "3. Eliminar Sede",
        "4. Listar Sedes Registradas"
    };

    bool ok;
    QString accion = QInputDialog::getItem(this, "Gestión de Sedes (Grafo)", 
                                           "Seleccione una acción:", opciones, 0, false, &ok);
    if (!ok || accion.isEmpty()) return;

    if (accion.startsWith("1.")) {
        // REGISTRAR SEDE
        QString cod = QInputDialog::getText(this, "Nueva Sede", "Código de Sede (Ej: S004):");
        if (cod.trimmed().isEmpty()) return;
        cod = cod.trimmed();

        if (grafoSedes->existeSede(cod.toStdString())) {
            QMessageBox::warning(this, "Error", "El código de sede ya existe en el sistema.");
            return;
        }

        QString nom = QInputDialog::getText(this, "Nueva Sede", "Nombre de la Sede (Ej: CinemaUSAC Roosevelt):");
        if (nom.trimmed().isEmpty()) return;

        QString dir = QInputDialog::getText(this, "Nueva Sede", "Dirección:");
        int salas = QInputDialog::getInt(this, "Nueva Sede", "Cantidad de Salas:", 5, 1, 50);
        QString tel = QInputDialog::getText(this, "Nueva Sede", "Teléfono (Ej: 2233-4455):");

        Sede nuevaSede(cod.toStdString(), nom.toStdString(), dir.toStdString(), salas, tel.toStdString());
        if (grafoSedes->insertarSede(nuevaSede)) {
            // PERSISTENCIA
            QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
            GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);
            QMessageBox::information(this, "Éxito", "Sede " + cod + " registrada como nuevo vértice en el Grafo.");
        }
    } 
    else if (accion.startsWith("2.")) {
        // EDITAR SEDE
        QList<Sede> lista;
        grafoSedes->obtenerTodasLasSedes(lista);
        if (lista.isEmpty()) {
            QMessageBox::warning(this, "Atención", "No hay sedes registradas.");
            return;
        }

        QStringList opcionesSedes;
        for (const auto& s : lista) {
            opcionesSedes.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
        }

        bool okSel;
        QString sel = QInputDialog::getItem(this, "Editar Sede", "Seleccione la Sede a modificar:", opcionesSedes, 0, false, &okSel);
        if (!okSel || sel.isEmpty()) return;

        QString cod = sel.split(" - ").first();
        NodoSede* nodoS = grafoSedes->buscarSede(cod.toStdString());
        if (nodoS == nullptr) return;

        QString nuevoNom = QInputDialog::getText(this, "Editar Sede", "Nuevo Nombre:", QLineEdit::Normal, QString::fromStdString(nodoS->sede.nombre));
        QString nuevaDir = QInputDialog::getText(this, "Editar Sede", "Nueva Dirección:", QLineEdit::Normal, QString::fromStdString(nodoS->sede.direccion));
        int nuevasSalas = QInputDialog::getInt(this, "Editar Sede", "Nueva Cantidad de Salas:", nodoS->sede.cantidad_salas, 1, 50);
        QString nuevoTel = QInputDialog::getText(this, "Editar Sede", "Nuevo Teléfono:", QLineEdit::Normal, QString::fromStdString(nodoS->sede.telefono));

        if (!nuevoNom.isEmpty()) nodoS->sede.nombre = nuevoNom.toStdString();
        if (!nuevaDir.isEmpty()) nodoS->sede.direccion = nuevaDir.toStdString();
        nodoS->sede.cantidad_salas = nuevasSalas;
        if (!nuevoTel.isEmpty()) nodoS->sede.telefono = nuevoTel.toStdString();

        // PERSISTENCIA
        QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
        GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);
        QMessageBox::information(this, "Éxito", "Sede " + cod + " actualizada correctamente.");
    }
    else if (accion.startsWith("3.")) {
        // ELIMINAR SEDE
        QList<Sede> lista;
        grafoSedes->obtenerTodasLasSedes(lista);
        if (lista.isEmpty()) {
            QMessageBox::warning(this, "Atención", "No hay sedes registradas.");
            return;
        }

        QStringList opcionesSedes;
        for (const auto& s : lista) {
            opcionesSedes.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
        }

        bool okSel;
        QString sel = QInputDialog::getItem(this, "Eliminar Sede", "Seleccione la Sede a eliminar:", opcionesSedes, 0, false, &okSel);
        if (!okSel || sel.isEmpty()) return;

        QString cod = sel.split(" - ").first();

        QMessageBox::StandardButton resp = QMessageBox::question(this, "Confirmar Eliminación", 
            "¿Seguro que desea eliminar la sede " + cod + "?\nSe eliminarán sus aristas y funciones programadas asociadas en cascada.",
            QMessageBox::Yes | QMessageBox::No);

        if (resp == QMessageBox::Yes) {
            // Eliminar funciones asociadas en el AVL
            QList<Funcion> funcs;
            arbolFunciones->obtenerFuncionesPorSede(cod.toStdString(), funcs);
            for (const auto& f : funcs) {
                QString rutaMatriz = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(f.archivo_asientos);
                QFile::remove(rutaMatriz);
                arbolFunciones->eliminar(f.codigo_funcion);
            }

            // Eliminar la sede del grafo (elimina aristas incidentes)
            grafoSedes->eliminarSede(cod.toStdString());
            grafoSedes->recalcularAristas(arbolFunciones);

            // PERSISTENCIA
            QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
            GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);
            QMessageBox::information(this, "Éxito", "Sede " + cod + " eliminada del grafo con sus funciones en cascada.");
        }
    }
    else if (accion.startsWith("4.")) {
        // LISTAR SEDES
        QList<Sede> lista;
        grafoSedes->obtenerTodasLasSedes(lista);
        if (lista.isEmpty()) {
            QMessageBox::information(this, "Sedes", "No hay sedes registradas en el grafo.");
            return;
        }

        QString info = "=== SEDES REGISTRADAS (VÉRTICES DEL GRAFO) ===\n\n";
        for (const auto& s : lista) {
            info += "• Código: " + QString::fromStdString(s.codigo) + "\n";
            info += "  Nombre: " + QString::fromStdString(s.nombre) + "\n";
            info += "  Dirección: " + QString::fromStdString(s.direccion) + "\n";
            info += "  Salas: " + QString::number(s.cantidad_salas) + " | Tel: " + QString::fromStdString(s.telefono) + "\n";
            
            // Aristas
            NodoSede* ns = grafoSedes->buscarSede(s.codigo);
            if (ns != nullptr && ns->listaAristas != nullptr) {
                info += "  Conexiones (películas compartidas): ";
                NodoArista* ar = ns->listaAristas;
                while (ar != nullptr) {
                    info += QString::fromStdString(ar->codigoDestino) + "(" + QString::number(ar->peso) + ") ";
                    ar = ar->siguiente;
                }
                info += "\n";
            } else {
                info += "  Conexiones: (Sin aristas activas)\n";
            }
            info += "----------------------------------------\n";
        }
        QMessageBox::information(this, "Listado de Sedes", info);
    }
}

void PanelAdmin::on_btnPeliculasPorSede_clicked() {
    QList<Sede> lista;
    grafoSedes->obtenerTodasLasSedes(lista);
    if (lista.isEmpty()) {
        QMessageBox::warning(this, "Atención", "No hay sedes registradas.");
        return;
    }

    QStringList opcionesSedes;
    for (const auto& s : lista) {
        opcionesSedes.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
    }

    bool ok;
    QString sel = QInputDialog::getItem(this, "Películas por Sede", "Seleccione la Sede a consultar:", opcionesSedes, 0, false, &ok);
    if (!ok || sel.isEmpty()) return;

    QString codSede = sel.split(" - ").first();
    QList<Funcion> funcs;
    arbolFunciones->obtenerFuncionesPorSede(codSede.toStdString(), funcs);

    if (funcs.isEmpty()) {
        QMessageBox::information(this, "Películas en Sede", "La sede " + codSede + " no tiene funciones programadas.");
        return;
    }

    QString info = "Películas y Funciones en " + sel + ":\n\n";
    for (const auto& f : funcs) {
        NodoBST* nodoP = arbolCartelera->buscar(f.pelicula);
        QString titulo = nodoP ? QString::fromStdString(nodoP->pelicula.titulo) : "Desconocido";
        QString gen = nodoP ? QString::fromStdString(nodoP->pelicula.genero) : "-";

        info += "• [" + QString::fromStdString(f.pelicula) + "] " + titulo + " (" + gen + ")\n";
        info += "   Función: " + QString::fromStdString(f.codigo_funcion) + " | Sala: " + QString::fromStdString(f.sala) + "\n";
        info += "   Horario: " + QString::fromStdString(f.horario) + " | Fecha: " + QString::fromStdString(f.fecha) + "\n";
        info += "----------------------------------------\n";
    }

    QMessageBox::information(this, "Cartelera de la Sede", info);
}

void PanelAdmin::on_btnCaminoBFS_clicked() {
    QList<Sede> lista;
    grafoSedes->obtenerTodasLasSedes(lista);
    if (lista.size() < 2) {
        QMessageBox::warning(this, "Atención", "Se requieren al menos 2 sedes para buscar caminos BFS.");
        return;
    }

    QStringList opcionesSedes;
    for (const auto& s : lista) {
        opcionesSedes.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
    }

    bool ok1, ok2;
    QString selOrigen = QInputDialog::getItem(this, "Camino Más Corto (BFS)", "Seleccione Sede de Origen:", opcionesSedes, 0, false, &ok1);
    if (!ok1 || selOrigen.isEmpty()) return;

    QString selDestino = QInputDialog::getItem(this, "Camino Más Corto (BFS)", "Seleccione Sede de Destino:", opcionesSedes, 0, false, &ok2);
    if (!ok2 || selDestino.isEmpty()) return;

    QString codOrigen = selOrigen.split(" - ").first();
    QString codDestino = selDestino.split(" - ").first();

    int saltos = 0;
    string resultado = grafoSedes->buscarCaminoMasCortoBFS(codOrigen.toStdString(), codDestino.toStdString(), saltos);

    QString mensaje = "=== BÚSQUEDA BFS DE CAMINO MÍNIMO (MENOR NÚMERO DE SALTOS) ===\n\n";
    mensaje += "Origen:  " + selOrigen + "\n";
    mensaje += "Destino: " + selDestino + "\n\n";
    mensaje += "Ruta calculada:\n" + QString::fromStdString(resultado);

    QMessageBox::information(this, "Resultado BFS", mensaje);
}

void PanelAdmin::on_btnRankingSedes_clicked() {
    QStringList ranking = grafoSedes->obtenerRankingAristas();
    if (ranking.isEmpty()) {
        QMessageBox::information(this, "Ranking de Sedes", "No hay aristas registradas en el grafo (ninguna sede comparte películas actualmente).");
        return;
    }

    QString info = "=== RANKING DE RELACIÓN ENTRE SEDES (MAYOR A MENOR AFINIDAD) ===\n\n";
    for (int i = 0; i < ranking.size(); i++) {
        info += QString::number(i + 1) + ". " + ranking[i] + "\n\n";
    }

    QMessageBox::information(this, "Ranking de Aristas del Grafo", info);
}

// ==========================================================
// VISOR DE IMÁGENES INTEGRADO (CUMPLE RÚBRICA)
// ==========================================================
void PanelAdmin::mostrarVisorImagen(QString rutaImagen) {
    // 1. Creamos una ventana emergente tipo Diálogo
    QDialog *visor = new QDialog(this);
    visor->setWindowTitle("Visor de Reportes Graphviz - CinemaUsac");
    visor->resize(900, 700); // Un tamaño amplio para ver bien

    // 2. Creamos los contenedores
    QVBoxLayout *layout = new QVBoxLayout(visor);
    QScrollArea *scrollArea = new QScrollArea(visor);
    QLabel *labelImagen = new QLabel();

    // 3. Cargamos la imagen generada
    QPixmap pixmap(rutaImagen);
    labelImagen->setPixmap(pixmap);
    labelImagen->setAlignment(Qt::AlignCenter);

    // 4. Armamos la ventana con Scroll por si la imagen es gigante
    scrollArea->setWidget(labelImagen);
    scrollArea->setWidgetResizable(true);

    layout->addWidget(scrollArea);
    visor->setLayout(layout);

    // 5. Mostramos la ventana
    visor->exec();
}
// ==========================================================
// MÓDULO DE CLIENTES (RECORRIDOS DEL ÁRBOL B)
// ==========================================================

void PanelAdmin::inordenClientes(NodoB* nodo, int& fila) {
    if (nodo == nullptr) return;
    int i;
    for (i = 0; i < nodo->n; i++) {
        if (!nodo->hoja) inordenClientes(nodo->hijos[i], fila);

        ui->tablaClientes->insertRow(fila);
        ui->tablaClientes->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].id)));
        ui->tablaClientes->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].nombre)));
        ui->tablaClientes->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].correo)));
        fila++;
    }
    if (!nodo->hoja) inordenClientes(nodo->hijos[i], fila);
}

void PanelAdmin::preordenClientes(NodoB* nodo, int& fila) {
    if (nodo == nullptr) return;
    int i;
    // Primero procesamos las claves del nodo actual (Raíz)
    for (i = 0; i < nodo->n; i++) {
        ui->tablaClientes->insertRow(fila);
        ui->tablaClientes->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].id)));
        ui->tablaClientes->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].nombre)));
        ui->tablaClientes->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].correo)));
        fila++;
    }
    // Luego bajamos a los hijos
    if (!nodo->hoja) {
        for (i = 0; i <= nodo->n; i++) {
            preordenClientes(nodo->hijos[i], fila);
        }
    }
}

void PanelAdmin::postordenClientes(NodoB* nodo, int& fila) {
    if (nodo == nullptr) return;
    int i;
    // Primero bajamos hasta las hojas
    if (!nodo->hoja) {
        for (i = 0; i <= nodo->n; i++) {
            postordenClientes(nodo->hijos[i], fila);
        }
    }
    // Luego procesamos las claves al regresar
    for (i = 0; i < nodo->n; i++) {
        ui->tablaClientes->insertRow(fila);
        ui->tablaClientes->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].id)));
        ui->tablaClientes->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].nombre)));
        ui->tablaClientes->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->claves[i].correo)));
        fila++;
    }
}

void PanelAdmin::on_btnListarClientes_clicked() {
    ui->tablaClientes->setRowCount(0); // Limpiamos la tabla
    int fila = 0;
    QString orden = ui->cmbOrdenClientes->currentText();

    if (orden == "Inorden") {
        inordenClientes(arbolClientes->raiz, fila);
    } else if (orden == "Preorden") {
        preordenClientes(arbolClientes->raiz, fila);
    } else if (orden == "Postorden") {
        postordenClientes(arbolClientes->raiz, fila);
    }
}

// ==========================================================
// CONSULTA DE RESERVAS POR CLIENTE (HASH)
// ==========================================================
void PanelAdmin::on_btnVerReservasCliente_clicked() {
    // 1. Verificamos qué fila seleccionó el usuario con el mouse
    int filaSeleccionada = ui->tablaClientes->currentRow();
    if (filaSeleccionada < 0) {
        QMessageBox::warning(this, "Atención", "Debe hacer clic en un cliente de la tabla primero.");
        return;
    }

    // 2. Extraemos el ID exacto de la columna 0 de esa fila
    QString idCliente = ui->tablaClientes->item(filaSeleccionada, 0)->text();

    // 3. Buscamos al cliente en el Árbol B (Búsqueda veloz)
    Cliente* c = arbolClientes->buscar(idCliente.toStdString());

    if (c == nullptr) return; // Por seguridad

    if (c->cantidad_reservas == 0) {
        QMessageBox::information(this, "Reservas", "El cliente " + QString::fromStdString(c->nombre) + " no tiene reservas asociadas.");
        return;
    }

    // 4. Iteramos sobre sus códigos de reserva y consultamos a la Tabla Hash en O(1)
    QString info = "Historial de Reservas para " + QString::fromStdString(c->nombre) + ":\n\n";
    for (int i = 0; i < c->cantidad_reservas; i++) {
        string cod_reserva = c->codigos_reservas[i];
        Reserva* r = tablaReservas->buscar(cod_reserva);

        if (r != nullptr) {
            info += "Código: " + QString::fromStdString(r->codigo_reserva) + "\n";
            info += "Función: " + QString::fromStdString(r->codigo_funcion) + "\n";
            info += "Asiento: [" + QString::number(r->fila) + "][" + QString::number(r->columna) + "]\n";
            info += "Fecha: " + QString::fromStdString(r->fecha_reserva) + "\n";
            info += "----------------------------\n";
        }
    }

    QMessageBox::information(this, "Reservas del Cliente", info);
}
// ==========================================================
// MÓDULO DE FUNCIONES (CRUD - ÁRBOL AVL)
// ==========================================================

void PanelAdmin::on_btnAgregarFuncion_clicked() {
    if (grafoSedes == nullptr || grafoSedes->getCantidadSedes() == 0) {
        QMessageBox::warning(this, "Atención", "No hay sedes registradas en el sistema. Registre una sede primero para asignarle funciones.");
        return;
    }

    QString cod = QInputDialog::getText(this, "Nueva Función", "Código de Función (Ej: F005):");
    if(cod.isEmpty()) return;

    // EXCEPCIÓN 1: La función ya existe
    if (arbolFunciones->buscar(cod.toStdString()) != nullptr) {
        QMessageBox::critical(this, "Error de Integridad", "El código de función ya existe.");
        return;
    }

    QString peli = QInputDialog::getText(this, "Nueva Función", "Código de Película (Ej: P001):");
    if(peli.isEmpty()) return;

    // EXCEPCIÓN 2: La película NO existe en el BST
    if (arbolCartelera->buscar(peli.toStdString()) == nullptr) {
        QMessageBox::critical(this, "Error de Integridad", "La película " + peli + " no existe en la cartelera. Registre la película primero.");
        return;
    }

    // Seleccionar Sede (Crear Conexión Fase 3)
    QList<Sede> listaSedes;
    grafoSedes->obtenerTodasLasSedes(listaSedes);
    QStringList opcionesSedes;
    for (const auto& s : listaSedes) {
        opcionesSedes.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
    }
    bool okSede;
    QString sedeSel = QInputDialog::getItem(this, "Asignar Sede", "Seleccione la Sede para la función (Crear Conexión):", opcionesSedes, 0, false, &okSede);
    if (!okSede || sedeSel.isEmpty()) return;
    QString codSede = sedeSel.split(" - ").first();

    QString fecha = QInputDialog::getText(this, "Nueva Función", "Fecha de Función (YYYY-MM-DD):", QLineEdit::Normal, QDate::currentDate().toString("yyyy-MM-dd"));
    if (fecha.trimmed().isEmpty()) return;

    QString horario = QInputDialog::getText(this, "Nueva Función", "Horario (HH:MM):");
    // EXCEPCIÓN 3: Formato de hora básico
    if(horario.length() != 5 || !horario.contains(":")) {
        QMessageBox::critical(this, "Error de Formato", "El horario debe tener el formato HH:MM (Ej: 15:30).");
        return;
    }

    QString sala = QInputDialog::getText(this, "Nueva Función", "Sala (Ej: Sala 3):");
    int filas = QInputDialog::getInt(this, "Nueva Función", "Filas (Max 50):", 10, 1, 50);
    int columnas = QInputDialog::getInt(this, "Nueva Función", "Columnas (Max 50):", 10, 1, 50);

    Funcion nuevaFunc(cod.toStdString(), peli.toStdString(), horario.toStdString(), sala.toStdString(), filas, columnas, codSede.toStdString(), fecha.toStdString());
    arbolFunciones->insertar(nuevaFunc);

    MatrizDispersa matrizVacia;
    matrizVacia.crearFuncion(filas, columnas);
    GestorJSON::persistirMatrizFuncion(nuevaFunc, &matrizVacia);
    
    // Recalcular conexiones del grafo de sedes
    grafoSedes->recalcularAristas(arbolFunciones);

    // PERSISTENCIA
    QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
    GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);

    QMessageBox::information(this, "Éxito", "Función asignada a la sede " + codSede + ".\nConexiones y ponderaciones del Grafo recalculadas exitosamente.");
}

void PanelAdmin::on_btnEditarFuncion_clicked() {
    QString cod = QInputDialog::getText(this, "Editar Función", "Ingrese el Código de Función a editar:");
    if(cod.isEmpty()) return;

    NodoAVL* nodo = arbolFunciones->buscar(cod.toStdString());
    if (nodo == nullptr) {
        QMessageBox::warning(this, "No Encontrado", "La función no existe en el sistema.");
        return;
    }

    // Pedimos los nuevos datos
    QString nuevoHorario = QInputDialog::getText(this, "Editar Función", "Nuevo Horario:", QLineEdit::Normal, QString::fromStdString(nodo->funcion.horario));
    QString nuevaSala = QInputDialog::getText(this, "Editar Función", "Nueva Sala:", QLineEdit::Normal, QString::fromStdString(nodo->funcion.sala));
    QString nuevaFecha = QInputDialog::getText(this, "Editar Función", "Nueva Fecha (YYYY-MM-DD):", QLineEdit::Normal, QString::fromStdString(nodo->funcion.fecha));

    if (!nuevoHorario.isEmpty()) nodo->funcion.horario = nuevoHorario.toStdString();
    if (!nuevaSala.isEmpty()) nodo->funcion.sala = nuevaSala.toStdString();
    if (!nuevaFecha.isEmpty()) nodo->funcion.fecha = nuevaFecha.toStdString();

    QMessageBox::StandardButton cambiarSede = QMessageBox::question(this, "Cambiar Sede", 
        "Sede actual: " + QString::fromStdString(nodo->funcion.sede) + "\n¿Desea cambiar la sede asignada a esta función?",
        QMessageBox::Yes | QMessageBox::No);
    if (cambiarSede == QMessageBox::Yes) {
        QList<Sede> listaSedes;
        grafoSedes->obtenerTodasLasSedes(listaSedes);
        QStringList opcionesSedes;
        for (const auto& s : listaSedes) {
            opcionesSedes.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
        }
        bool okS;
        QString sedeSel = QInputDialog::getItem(this, "Asignar Sede", "Seleccione la nueva Sede:", opcionesSedes, 0, false, &okS);
        if (okS && !sedeSel.isEmpty()) {
            nodo->funcion.sede = sedeSel.split(" - ").first().toStdString();
        }
    }

    // Recalcular conexiones
    grafoSedes->recalcularAristas(arbolFunciones);

    // PERSISTENCIA
    QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
    GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);

    QMessageBox::information(this, "Éxito", "Función modificada correctamente y grafo actualizado.");
}

void PanelAdmin::on_btnEliminarFuncion_clicked() {
    QString cod = QInputDialog::getText(this, "Eliminar Función", "Ingrese el Código de Función a eliminar:");
    if(cod.isEmpty()) return;

    NodoAVL* nodo = arbolFunciones->buscar(cod.toStdString());
    if (nodo == nullptr) {
        QMessageBox::warning(this, "No Encontrado", "La función no existe.");
        return;
    }

    QMessageBox::StandardButton resp = QMessageBox::question(this, "Confirmar",
                                                             "¿Seguro que desea eliminar la función " + cod + "? También se borrará su archivo de asientos.",
                                                             QMessageBox::Yes | QMessageBox::No);

    if (resp == QMessageBox::Yes) {
        // 1. Borrar archivo JSON físico de la computadora
        QString rutaArchivo = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(nodo->funcion.archivo_asientos);
        QFile archivo(rutaArchivo);
        if (archivo.exists()) {
            archivo.remove();
        }

        // 2. Eliminar del Árbol AVL
        arbolFunciones->eliminar(cod.toStdString());
        
        // 3. Recalcular aristas del grafo
        grafoSedes->recalcularAristas(arbolFunciones);

        // PERSISTENCIA
        QString rutaBase = QCoreApplication::applicationDirPath() + "/peliculas.json";
        GestorJSON::persistirPeliculasYFunciones(rutaBase, arbolCartelera, arbolFunciones, grafoSedes);

        QMessageBox::information(this, "Éxito", "Función y archivo eliminados. Conexiones del grafo recalculadas.");
    }
}
// ==========================================================
// MÓDULO DE MATRIZ POR FUNCIÓN (ADMINISTRADOR)
// ==========================================================
void PanelAdmin::on_btnCargarMatrizFuncion_clicked() {
    QStringList funcionesDisp;
    arbolFunciones->obtenerTodasLasFunciones(funcionesDisp);
    
    if (funcionesDisp.isEmpty()) {
        QMessageBox::information(this, "Cargar Sala", "No hay funciones registradas en el sistema.");
        return;
    }
    
    bool ok;
    QString seleccion = QInputDialog::getItem(this, "Seleccionar Función Global", 
                                              "Seleccione una función para cargar su mapa de asientos:", 
                                              funcionesDisp, 0, false, &ok);
    if (ok && !seleccion.isEmpty()) {
        QString codFuncion = seleccion.split(" - ").first();
        NodoAVL* nodoF = arbolFunciones->buscar(codFuncion.toStdString());
        if (nodoF != nullptr) {
            funcionActivaEnPantalla = nodoF->funcion;
            GestorJSON::cargarMatrizFuncion(funcionActivaEnPantalla, salaCine);
            dibujarMatriz();
            QMessageBox::information(this, "Matriz Cargada", "Se ha cargado la sala para la función seleccionada.");
        }
    }
}

void PanelAdmin::on_tablaCartelera_cellClicked(int row, int column) {
    Q_UNUSED(column);
    QString codPelicula = ui->tablaCartelera->item(row, 0)->text();
    QString tituloPelicula = ui->tablaCartelera->item(row, 1)->text();
    
    QStringList funcionesDisp;
    arbolFunciones->obtenerFuncionesPorPelicula(codPelicula.toStdString(), funcionesDisp);
    
    if (funcionesDisp.isEmpty()) {
        QMessageBox::information(this, "Funciones", "No hay funciones registradas para esta película.");
        return;
    }
    
    bool ok;
    QString seleccion = QInputDialog::getItem(this, "Seleccionar Función", 
                                              "Funciones para: " + tituloPelicula + "\nSeleccione una para cargar su mapa de asientos:", 
                                              funcionesDisp, 0, false, &ok);
    if (ok && !seleccion.isEmpty()) {
        QString codFuncion = seleccion.split(" - ").first();
        NodoAVL* nodoF = arbolFunciones->buscar(codFuncion.toStdString());
        if (nodoF != nullptr) {
            funcionActivaEnPantalla = nodoF->funcion;
            GestorJSON::cargarMatrizFuncion(funcionActivaEnPantalla, salaCine);
            dibujarMatriz();
            QMessageBox::information(this, "Matriz Cargada", "Se ha cargado la sala para la función seleccionada.");
        }
    }
}

void PanelAdmin::on_btnBuscarPelicula_clicked() {
    QString nombre = QInputDialog::getText(this, "Buscar Película", "Ingrese el título exacto o parte del título:");
    if(nombre.trimmed().isEmpty()) return;

    NodoBST* resultado = arbolCartelera->buscarPorNombre(nombre.toStdString());
    if (resultado != nullptr) {
        QString info = "Película Encontrada:\n\n";
        info += "Código: " + QString::fromStdString(resultado->pelicula.codigo) + "\n";
        info += "Título: " + QString::fromStdString(resultado->pelicula.titulo) + "\n";
        info += "Género: " + QString::fromStdString(resultado->pelicula.genero) + "\n";
        info += "Duración: " + QString::number(resultado->pelicula.duracion) + " min\n";
        info += "Estreno: " + QString::fromStdString(resultado->pelicula.fecha_estreno) + "\n";
        info += "Fin: " + QString::fromStdString(resultado->pelicula.fecha_fin);
        
        QMessageBox::information(this, "Búsqueda Exitosa", info);
    } else {
        QMessageBox::warning(this, "No encontrada", "No se encontró ninguna película que coincida con '" + nombre + "'.");
    }
}

// Reemplaza tu viejo on_btnLiberarAsiento_clicked por este:
void PanelAdmin::on_btnLiberarAsiento_clicked() {
    if (funcionActivaEnPantalla.codigo_funcion == "") {
        QMessageBox::warning(this, "Atención", "Primero debe cargar la matriz de una función usando el botón 'Cargar Matriz'.");
        return;
    }

    int fila = QInputDialog::getInt(this, "Liberar", "Fila del asiento:", 1, 1, salaCine->totalFilas);
    int col = QInputDialog::getInt(this, "Liberar", "Columna del asiento:", 1, 1, salaCine->totalColumnas);

    salaCine->cancelar(fila, col); // Elimina de la matriz en memoria
    GestorJSON::persistirMatrizFuncion(funcionActivaEnPantalla, salaCine); // Actualiza el JSON físico

    dibujarMatriz(); // Redibuja
    QMessageBox::information(this, "Éxito", "Asiento liberado y archivo JSON actualizado.");
}

// ==========================================================
// MÓDULO BLOCKCHAIN Y SEGURIDAD (FASE 3)
// ==========================================================

void PanelAdmin::on_btnGenerarBloque_clicked() {
    if (blockchain->getCantidadPendientes() == 0) {
        auto resp = QMessageBox::question(this, "Generar Bloque", 
            "No hay transacciones pendientes en la cola temporal.\n¿Desea generar un bloque de control o esperar transacciones de clientes?",
            QMessageBox::Yes | QMessageBox::No);
        if (resp != QMessageBox::Yes) return;
    }

    Bloque* nuevo = blockchain->generarNuevoBloque();
    if (nuevo) {
        QString info = QString("¡Bloque #%1 Minado y Persistido Exitosamente!\n\n"
                               "Timestamp: %2\n"
                               "Nonce: %3\n"
                               "Transacciones incluidas: %4\n"
                               "Root Merkle: %5\n"
                               "Previous Hash: %6\n"
                               "Hash: %7\n\n"
                               "Se guardó en: blocks/block%1.json")
                           .arg(nuevo->index)
                           .arg(QString::fromStdString(nuevo->timestamp))
                           .arg(nuevo->nonce)
                           .arg(nuevo->cantidadTransacciones)
                           .arg(QString::fromStdString(nuevo->rootMerkle))
                           .arg(QString::fromStdString(nuevo->previousHash))
                           .arg(QString::fromStdString(nuevo->hash));
        QMessageBox::information(this, "Bloque Generado", info);
        on_btnReporteBlockchain_clicked();
    } else {
        QMessageBox::critical(this, "Error", "No se pudo generar el bloque.");
    }
}

void PanelAdmin::on_btnVentasTotales_clicked() {
    int totalBoletos = 0;
    double montoTotal = 0.0;
    QString desglose = "";
    blockchain->obtenerResumenVentas(totalBoletos, montoTotal, desglose);

    QDialog dlg(this);
    dlg.setWindowTitle("Ventas Totales Registradas en Blockchain");
    dlg.resize(750, 480);
    dlg.setStyleSheet("QDialog { background-color: #1E1E2F; }");
    QVBoxLayout* layout = new QVBoxLayout(&dlg);

    QLabel* lblHeader = new QLabel(QString("<b>Total Boletos Vendidos:</b> %1 &nbsp;&nbsp;|&nbsp;&nbsp; <b>Monto Total Recaudado:</b> Q%2")
                                   .arg(totalBoletos).arg(montoTotal, 0, 'f', 2), &dlg);
    lblHeader->setStyleSheet("font-size: 14px; color: #00F2C3; padding: 10px; background-color: #27293D; border: 1px solid #00F2C3; border-radius: 6px;");
    layout->addWidget(lblHeader);

    QTextEdit* txtDesglose = new QTextEdit(&dlg);
    txtDesglose->setReadOnly(true);
    txtDesglose->setText(desglose);
    txtDesglose->setStyleSheet("font-family: 'Consolas', 'Courier New', monospace; font-size: 12px; background-color: #27293D; color: #FFFFFF; border: 1px solid #1D8CF8; border-radius: 6px; padding: 12px; line-height: 1.4;");
    layout->addWidget(txtDesglose);

    QPushButton* btnCerrar = new QPushButton("Cerrar Resumen", &dlg);
    btnCerrar->setStyleSheet("background-color: #1D8CF8; color: white; font-weight: bold; font-size: 12px; padding: 8px; border-radius: 4px;");
    connect(btnCerrar, &QPushButton::clicked, &dlg, &QDialog::accept);
    layout->addWidget(btnCerrar);

    dlg.exec();
}

void PanelAdmin::on_btnReporteBlockchain_clicked() {
    QString dot = blockchain->generarDotBlockchain();
    QString rutaBase = QCoreApplication::applicationDirPath();
    QString rutaDot = rutaBase + "/reporte_blockchain.dot";
    QString rutaPng = rutaBase + "/reporte_blockchain.png";

    QFile file(rutaDot);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "No se pudo crear el archivo DOT de la Blockchain.");
        return;
    }
    QTextStream out(&file);
    out << dot;
    file.close();

    QString comando = QString("dot -Tpng \"%1\" -o \"%2\"").arg(rutaDot).arg(rutaPng);
    system(comando.toStdString().c_str());

    mostrarVisorImagen(rutaPng);
}

void PanelAdmin::on_btnReporteMerkle_clicked() {
    if (blockchain->getTotalBloques() == 0) {
        QMessageBox::information(this, "Árbol de Merkle", "No hay bloques en la Blockchain para generar su Árbol de Merkle.");
        return;
    }

    int maxIdx = blockchain->getTotalBloques() - 1;
    Bloque* ult = blockchain->getUltimoBloque();
    int defVal = ult ? ult->index : 0;

    bool ok;
    int idx = QInputDialog::getInt(this, "Árbol de Merkle", 
                                   QString("Ingrese el índice del bloque a inspeccionar (0 a %1):").arg(maxIdx), 
                                   defVal, 0, maxIdx, 1, &ok);
    if (!ok) return;

    QString dot = blockchain->generarDotMerkleBloque(idx);
    QString rutaBase = QCoreApplication::applicationDirPath();
    QString rutaDot = rutaBase + QString("/reporte_merkle_block%1.dot").arg(idx);
    QString rutaPng = rutaBase + QString("/reporte_merkle_block%1.png").arg(idx);

    QFile file(rutaDot);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "No se pudo crear el archivo DOT del Árbol de Merkle.");
        return;
    }
    QTextStream out(&file);
    out << dot;
    file.close();

    QString comando = QString("dot -Tpng \"%1\" -o \"%2\"").arg(rutaDot).arg(rutaPng);
    system(comando.toStdString().c_str());

    mostrarVisorImagen(rutaPng);
}

// ==========================================================
// PERSISTENCIA COMPRIMIDA LZW (.edd) - FASE 3
// ==========================================================
bool PanelAdmin::guardarPersistenciaLZW() {
    QString appDir = QCoreApplication::applicationDirPath();
    
    // 1. Persistir clientes y reservas en clientes.json
    QString rutaClientes = appDir + "/clientes.json";
    GestorJSON::persistirClientesYReservas(rutaClientes, arbolClientes, tablaReservas);

    // 2. Persistir sedes, peliculas y funciones comprimidos en .edd (LZW)
    QString rep;
    return GestorPersistenciaEDD::guardarEstadoCompleto(appDir, grafoSedes, arbolCartelera, arbolFunciones, rep);
}

bool PanelAdmin::cargarPersistenciaLZW() {
    QString appDir = QCoreApplication::applicationDirPath();
    QString rep;
    bool ok = GestorPersistenciaEDD::cargarEstadoCompleto(appDir, grafoSedes, arbolCartelera, arbolFunciones, rep);
    if (ok) {
        refrescarInterfaz();
    }
    return ok;
}

void PanelAdmin::on_btnPersistirLZW_clicked() {
    QString appDir = QCoreApplication::applicationDirPath();
    QString rep;
    bool ok = GestorPersistenciaEDD::guardarEstadoCompleto(appDir, grafoSedes, arbolCartelera, arbolFunciones, rep);

    QDialog dlg(this);
    dlg.setWindowTitle("Persistencia LZW - Archivos .edd");
    dlg.resize(580, 360);
    dlg.setStyleSheet("QDialog { background-color: #1E1E2F; }");
    QVBoxLayout* layout = new QVBoxLayout(&dlg);

    QTextEdit* txt = new QTextEdit(&dlg);
    txt->setReadOnly(true);
    txt->setText(rep);
    txt->setStyleSheet("font-family: 'Consolas', monospace; font-size: 12px; background-color: #27293D; color: #00F2C3; border: 1px solid #00F2C3; border-radius: 6px; padding: 12px; line-height: 1.4;");
    layout->addWidget(txt);

    QPushButton* btnCerrar = new QPushButton("Cerrar", &dlg);
    btnCerrar->setStyleSheet("background-color: #00F2C3; color: #1E1E2F; font-weight: bold; font-size: 12px; padding: 8px; border-radius: 4px;");
    connect(btnCerrar, &QPushButton::clicked, &dlg, &QDialog::accept);
    layout->addWidget(btnCerrar);

    dlg.exec();
}

void PanelAdmin::on_btnCargarLZW_clicked() {
    QString appDir = QCoreApplication::applicationDirPath();
    QString rep;
    bool ok = GestorPersistenciaEDD::cargarEstadoCompleto(appDir, grafoSedes, arbolCartelera, arbolFunciones, rep);
    if (ok) {
        refrescarInterfaz();
        QMessageBox::information(this, "Restauración LZW (.edd)", rep);
    } else {
        QMessageBox::warning(this, "Aviso Persistencia LZW", rep);
    }
}