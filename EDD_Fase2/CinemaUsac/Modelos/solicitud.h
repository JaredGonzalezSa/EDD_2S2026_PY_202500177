#ifndef SOLICITUD_H
#define SOLICITUD_H

#include <string>

using namespace std;

class Solicitud {
public:
    int id;
    string nombre;
    string telefono;
    string tipo;
    string descripcion;
    string fecha;
    string estado; // Pendiente, En proceso, Atendida, Rechazada

    // Constructores
    Solicitud();
    Solicitud(int id, string nom, string tel, string tip, string desc, string fec, string est);
};

#endif // SOLICITUD_H