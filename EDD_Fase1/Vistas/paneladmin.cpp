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
}

// ==========================================================
// MÓDULO DE CARTELERA (BST)
// ==========================================================

void PanelAdmin::on_btnCargaMasiva_clicked() {
    QString rutaArchivo = QFileDialog::getOpenFileName(this, "Seleccionar Archivo CSV", "", "CSV Files (*.csv)");

    if(!rutaArchivo.isEmpty()) {
        arbolCartelera->cargarDesdeCSV(rutaArchivo.toStdString());
        QMessageBox::information(this, "Éxito", "Carga masiva completada.");
        actualizarTabla();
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

void PanelAdmin::on_btnCrearSala_clicked() {
    int filas = QInputDialog::getInt(this, "Configurar Sala", "Cantidad de Filas:", 10, 1, 100);
    int columnas = QInputDialog::getInt(this, "Configurar Sala", "Cantidad de Columnas:", 10, 1, 100);

    salaCine->crearFuncion(filas, columnas);

    // ---- INYECCIÓN DE PRUEBA ----
    // Ocupamos los asientos [2,3] y [4,5] automáticamente para probar
    salaCine->reservar(2, 3, "Juan (Prueba)");
    salaCine->reservar(4, 5, "Maria (Test)");
    // -----------------------------

    QMessageBox::information(this, "Sala Creada", "Matriz de " + QString::number(filas) + "x" + QString::number(columnas) + " generada.\nSe añadieron 2 asientos ocupados de prueba (Rojos).");

    dibujarMatriz();
}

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
    if(cod.isEmpty()) return; // Si el usuario cancela, detenemos todo

    QString tit = QInputDialog::getText(this, "Agregar", "Título:");
    QString gen = QInputDialog::getText(this, "Agregar", "Género:");
    int dur = QInputDialog::getInt(this, "Agregar", "Duración (minutos):", 120, 1, 500);
    QString clas = QInputDialog::getText(this, "Agregar", "Clasificación (Ej: B15):");
    QString idio = QInputDialog::getText(this, "Agregar", "Idioma:");
    QString est = QInputDialog::getText(this, "Agregar", "Fecha Estreno (AAAA-MM-DD):");
    QString fin = QInputDialog::getText(this, "Agregar", "Fecha Fin (AAAA-MM-DD):");

    // Instanciamos con todos los datos y lo metemos al BST
    Pelicula p(cod.toStdString(), tit.toStdString(), gen.toStdString(), dur,
               clas.toStdString(), idio.toStdString(), est.toStdString(), fin.toStdString());

    arbolCartelera->insertar(p);
    actualizarTabla();
    QMessageBox::information(this, "Éxito", "Película agregada al árbol BST.");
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
        arbolCartelera->eliminar(cod.toStdString()); // Llamamos a la lógica del BST
        actualizarTabla(); // Refrescamos la UI
        QMessageBox::information(this, "Éxito", "Película eliminada correctamente.");
    }
}

void PanelAdmin::on_btnLiberarAsiento_clicked() {
    int fila = QInputDialog::getInt(this, "Liberar", "Fila del asiento:", 1, 1, 100);
    int col = QInputDialog::getInt(this, "Liberar", "Columna del asiento:", 1, 1, 100);

    // Llamamos al método que ya habíamos creado en la clase MatrizDispersa
    salaCine->cancelar(fila, col);
    dibujarMatriz(); // Refrescamos el mapa visual
}

void PanelAdmin::on_btnCerrarSesion_clicked() {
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
void PanelAdmin::on_btnEliminarFuncion_clicked() {
    QMessageBox::StandardButton resp = QMessageBox::question(this, "Eliminar Función",
                                                             "¿Seguro que desea eliminar la función activa y borrar todas las reservas?",
                                                             QMessageBox::Yes | QMessageBox::No);
    if(resp == QMessageBox::Yes) {
        salaCine->eliminarFuncion();
        dibujarMatriz(); // Limpia la tabla visual
        QMessageBox::information(this, "Éxito", "La función ha sido eliminada.");
    }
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