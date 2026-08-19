#include "panelcliente.h"
#include "ui_panelcliente.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QStringList>
#include <QDate> // Para obtener la fecha automática de la solicitud

PanelCliente::PanelCliente(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelCliente)
{
    ui->setupUi(this);

    arbolCartelera = nullptr;
    listaPromos = nullptr;
    listaSolicitudes = nullptr;
    salaCine = nullptr;

    // Configuración visual estandarizada para las tablas
    ui->tablaCarteleraCliente->setColumnCount(8);
    QStringList headers = {"CÓDIGO", "TÍTULO", "GÉNERO", "DURACIÓN", "CLASIF", "IDIOMA", "ESTRENO", "FIN"};
    ui->tablaCarteleraCliente->setHorizontalHeaderLabels(headers);
    ui->tablaCarteleraCliente->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tablaCarteleraCliente->setEditTriggers(QAbstractItemView::NoEditTriggers);

    ui->tablaSalaCliente->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tablaSalaCliente->horizontalHeader()->setDefaultSectionSize(60); // Asientos cuadrados
    ui->tablaSalaCliente->verticalHeader()->setDefaultSectionSize(60);
}

PanelCliente::~PanelCliente() {
    delete ui;
}

void PanelCliente::setEstructuras(ArbolBST* arbol, ListaPromociones* promos, ListaSolicitudes* sol, MatrizDispersa* sala) {
    this->arbolCartelera = arbol;
    this->listaPromos = promos;
    this->listaSolicitudes = sol;
    this->salaCine = sala;
}

// ==========================================================
// REFRESCO DE INTERFAZ (SE EJECUTA AL INICIAR SESIÓN COMO CLIENTE)
// ==========================================================
void PanelCliente::refrescarInterfaz() {
    if (!arbolCartelera || !salaCine) return;

    // 1. Llenar Cartelera Inorden
    ui->tablaCarteleraCliente->setRowCount(0);
    int fila = 0;
    inordenTablaCliente(arbolCartelera->raiz, fila);

    // 2. Dibujar Matriz de Asientos
    dibujarMatrizCliente();

    // 3. NUEVO: Cargar Promociones Activas
    ui->listaPromosCliente->clear();
    ui->listaBeneficiosCliente->clear();
    if(listaPromos->primero != nullptr) {
        NodoPromocion* aux = listaPromos->primero;
        do {
            // Mostramos código, nombre y la vigencia
            QString itemVisual = QString::fromStdString(aux->promocion.codigo + " - " + aux->promocion.nombre + " (Válido: " + aux->promocion.vigencia + ")");
            ui->listaPromosCliente->addItem(itemVisual);
            aux = aux->siguiente;
        } while (aux != listaPromos->primero);
    }
}

void PanelCliente::inordenTablaCliente(NodoBST* nodo, int& fila) {
    if (nodo != nullptr) {
        inordenTablaCliente(nodo->izquierdo, fila);

        ui->tablaCarteleraCliente->insertRow(fila);
        ui->tablaCarteleraCliente->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.codigo)));
        ui->tablaCarteleraCliente->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.titulo)));
        ui->tablaCarteleraCliente->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.genero)));
        ui->tablaCarteleraCliente->setItem(fila, 3, new QTableWidgetItem(QString::number(nodo->pelicula.duracion) + " min"));
        ui->tablaCarteleraCliente->setItem(fila, 4, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.clasificacion)));
        ui->tablaCarteleraCliente->setItem(fila, 5, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.idioma)));
        ui->tablaCarteleraCliente->setItem(fila, 6, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_estreno)));
        ui->tablaCarteleraCliente->setItem(fila, 7, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_fin)));
        fila++;

        inordenTablaCliente(nodo->derecho, fila);
    }
}

void PanelCliente::dibujarMatrizCliente() {
    if(salaCine->totalFilas == 0 || salaCine->totalColumnas == 0) return;

    ui->tablaSalaCliente->clear();
    ui->tablaSalaCliente->setRowCount(salaCine->totalFilas);
    ui->tablaSalaCliente->setColumnCount(salaCine->totalColumnas);

    QStringList headersCol, headersRow;
    for(int i = 1; i <= salaCine->totalColumnas; i++) headersCol << QString::number(i);
    for(int i = 1; i <= salaCine->totalFilas; i++) headersRow << QString::number(i);

    ui->tablaSalaCliente->setHorizontalHeaderLabels(headersCol);
    ui->tablaSalaCliente->setVerticalHeaderLabels(headersRow);

    // PASO 1: Todo verde (Libre)
    for(int f = 0; f < salaCine->totalFilas; f++) {
        for(int c = 0; c < salaCine->totalColumnas; c++) {
            QTableWidgetItem *asientoVacio = new QTableWidgetItem("Libre");
            asientoVacio->setBackground(QColor("#4CAF50")); // Verde
            asientoVacio->setForeground(QColor("white"));
            asientoVacio->setTextAlignment(Qt::AlignCenter);
            ui->tablaSalaCliente->setItem(f, c, asientoVacio);
        }
    }

    // PASO 2: Nodos ocupados en Rojo
    if(salaCine->raiz != nullptr) {
        NodoMatriz* auxFila = salaCine->raiz->abajo;
        while(auxFila != nullptr) {
            NodoMatriz* auxCol = auxFila->derecha;
            while(auxCol != nullptr) {
                QTableWidgetItem *asientoOcupado = new QTableWidgetItem(QString::fromStdString(auxCol->cliente));
                asientoOcupado->setBackground(QColor("#E50914")); // Rojo Netflix
                asientoOcupado->setForeground(QColor("white"));
                asientoOcupado->setTextAlignment(Qt::AlignCenter);

                ui->tablaSalaCliente->setItem(auxFila->fila - 1, auxCol->columna - 1, asientoOcupado);

                auxCol = auxCol->derecha;
            }
            auxFila = auxFila->abajo;
        }
    }
}

// ==========================================================
// BÚSQUEDA BINARIA EN BST
// ==========================================================
NodoBST* PanelCliente::buscarPeliculaRecursivo(NodoBST* nodo, string codigo) {
    if (nodo == nullptr || nodo->pelicula.codigo == codigo)
        return nodo;

    // Algoritmo de busqueda del BST logarítmico (O(log n))
    if (codigo < nodo->pelicula.codigo)
        return buscarPeliculaRecursivo(nodo->izquierdo, codigo);
    else
        return buscarPeliculaRecursivo(nodo->derecho, codigo);
}

void PanelCliente::on_btnBuscarPelicula_clicked() {
    QString codBuscado = ui->txtBuscarPelicula->text();
    if(codBuscado.isEmpty()) return;

    NodoBST* resultado = buscarPeliculaRecursivo(arbolCartelera->raiz, codBuscado.toStdString());

    if (resultado != nullptr) {
        // Concatenamos todos los datos requeridos por la rúbrica
        QString info = "Código: " + QString::fromStdString(resultado->pelicula.codigo) + "\n" +
                       "Título: " + QString::fromStdString(resultado->pelicula.titulo) + "\n" +
                       "Género: " + QString::fromStdString(resultado->pelicula.genero) + "\n" +
                       "Duración: " + QString::number(resultado->pelicula.duracion) + " min\n" +
                       "Clasificación: " + QString::fromStdString(resultado->pelicula.clasificacion) + "\n" +
                       "Idioma: " + QString::fromStdString(resultado->pelicula.idioma) + "\n" +
                       "Estreno: " + QString::fromStdString(resultado->pelicula.fecha_estreno) + "\n" +
                       "Fin Cartelera: " + QString::fromStdString(resultado->pelicula.fecha_fin);

        QMessageBox::information(this, "Detalles de la Película", info);
    } else {
        QMessageBox::warning(this, "No Encontrada", "No existe una película con el código " + codBuscado + " en cartelera.");
    }
}

// ==========================================================
// RESERVAS EN LA MATRIZ
// ==========================================================
void PanelCliente::on_btnReservarAsiento_clicked() {
    if(salaCine->totalFilas == 0) {
        QMessageBox::warning(this, "Aviso", "Aún no hay funciones disponibles.");
        return;
    }

    QString cliente = QInputDialog::getText(this, "Reserva", "Ingrese su nombre para reservar:");
    if(cliente.isEmpty()) return;

    int fila = QInputDialog::getInt(this, "Reserva", "Fila del asiento deseado:", 1, 1, salaCine->totalFilas);
    int col = QInputDialog::getInt(this, "Reserva", "Columna del asiento deseado:", 1, 1, salaCine->totalColumnas);

    // Validación estricta: Comprobar si el asiento ya existe en la matriz dispersa
    NodoMatriz* nodoFila = salaCine->buscarFila(fila);
    if (nodoFila != nullptr) {
        NodoMatriz* aux = nodoFila->derecha;
        while(aux != nullptr) {
            if(aux->columna == col) {
                QMessageBox::warning(this, "Asiento Ocupado", "Ese asiento ya está ocupado por " + QString::fromStdString(aux->cliente) + ". Por favor busque otro asiento disponible de color verde.");
                return; // Cortamos la ejecución para cumplir la restricción
            }
            aux = aux->derecha;
        }
    }

    // Si pasamos la validación, procesamos la reserva en C++
    salaCine->reservar(fila, col, cliente.toStdString());
    QMessageBox::information(this, "Éxito", "Asiento [" + QString::number(fila) + "][" + QString::number(col) + "] reservado.");
    dibujarMatrizCliente(); // Refrescar el mapa al instante
}

void PanelCliente::on_btnCancelarReserva_clicked() {
    int fila = QInputDialog::getInt(this, "Cancelar", "Fila del asiento:", 1, 1, 100);
    int col = QInputDialog::getInt(this, "Cancelar", "Columna del asiento:", 1, 1, 100);

    salaCine->cancelar(fila, col);
    dibujarMatrizCliente();
}


void PanelCliente::on_btnCerrarSesion_clicked() {
    emit salirAlLogin(); // Dispara la señal
}



// ==========================================================
// MÓDULO DE PROMOCIONES (CLIENTE)
// ==========================================================
void PanelCliente::on_listaPromosCliente_itemClicked(QListWidgetItem *item) {
    ui->listaBeneficiosCliente->clear();

    QString codPromo = item->text().split(" - ").first();

    NodoPromocion* aux = listaPromos->primero;
    if(aux == nullptr) return;

    // Recorremos la Lista Circular de Listas
    do {
        if(aux->promocion.codigo == codPromo.toStdString()) {
            NodoBeneficio* auxBen = aux->promocion.beneficios->primero;
            while(auxBen != nullptr) {
                QString textoBen = QString::fromStdString("[" + auxBen->beneficio.tipo + "] " + auxBen->beneficio.descripcion + " | Valor: " + auxBen->beneficio.valor);
                ui->listaBeneficiosCliente->addItem(textoBen);
                auxBen = auxBen->siguiente;
            }
            break;
        }
        aux = aux->siguiente;
    } while (aux != listaPromos->primero);
}

// ==========================================================
// MÓDULO DE SOLICITUDES ESPECIALES (CLIENTE)
// ==========================================================
void PanelCliente::on_btnCrearSolicitud_clicked() {
    QString nombre = QInputDialog::getText(this, "Nueva Solicitud", "Su Nombre:");
    if(nombre.isEmpty()) return;

    QString telefono = QInputDialog::getText(this, "Nueva Solicitud", "Teléfono de contacto:");
    if(telefono.isEmpty()) return;

    // Usamos un combobox emergente para el tipo de solicitud
    QStringList tipos = {"Cumpleaños", "Aniversario", "Requerimiento especial", "Queja", "Sugerencia"};
    QString tipo = QInputDialog::getItem(this, "Nueva Solicitud", "Tipo de solicitud:", tipos, 0, false);

    QString descripcion = QInputDialog::getText(this, "Nueva Solicitud", "Descripción detallada:");

    // Obtenemos la fecha actual del sistema
    QString fecha = QDate::currentDate().toString("yyyy-MM-dd");

    // Registramos en la Lista Circular Doblemente Enlazada
    listaSolicitudes->registrarSolicitud(nombre.toStdString(), telefono.toStdString(), tipo.toStdString(), descripcion.toStdString(), fecha.toStdString());

    QMessageBox::information(this, "Enviado", "Su solicitud ha sido registrada con éxito y está 'Pendiente' de revisión por el administrador.");
}

void PanelCliente::on_btnConsultarSolicitud_clicked() {
    QString telefono = QInputDialog::getText(this, "Consultar Solicitud", "Ingrese el teléfono con el que registró la solicitud:");
    if(telefono.isEmpty()) return;

    if (listaSolicitudes->primero == nullptr) {
        QMessageBox::warning(this, "Sin resultados", "No hay solicitudes registradas en el sistema.");
        return;
    }

    NodoSolicitud* aux = listaSolicitudes->primero;
    bool encontrada = false;
    QString resultados = "--- Sus Solicitudes ---\n\n";

    // Recorremos buscando coincidencias por teléfono
    do {
        if (aux->solicitud.telefono == telefono.toStdString()) {
            resultados += "No. Solicitud: " + QString::number(aux->solicitud.id) + "\n";
            resultados += "Tipo: " + QString::fromStdString(aux->solicitud.tipo) + "\n";
            resultados += "Descripción: " + QString::fromStdString(aux->solicitud.descripcion) + "\n";
            resultados += "Fecha: " + QString::fromStdString(aux->solicitud.fecha) + "\n";
            resultados += "ESTADO: " + QString::fromStdString(aux->solicitud.estado) + "\n";
            resultados += "------------------------\n";
            encontrada = true;
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    if (encontrada) {
        QMessageBox::information(this, "Estado de Solicitudes", resultados);
    } else {
        QMessageBox::warning(this, "No Encontrada", "No se encontraron solicitudes asociadas al número " + telefono);
    }
}