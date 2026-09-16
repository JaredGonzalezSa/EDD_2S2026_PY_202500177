#ifndef NODOBST_H
#define NODOBST_H

#include "pelicula.h"

class NodoBST {
public:
    Pelicula pelicula;
    NodoBST* izquierdo;
    NodoBST* derecho;

    // Constructor
    NodoBST(Pelicula p);
};

#endif // NODOBST_H