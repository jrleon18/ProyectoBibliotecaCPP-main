#ifndef PRESTAMO_H
#define PRESTAMO_H

#include <queue>
#include <string>
#include <vector>
#include "AVL.h"

using namespace std;

struct Solicitud {

    int idLibro;

    string usuario;
};

class Prestamo {

private:

    queue<Solicitud> cola;

    vector<Solicitud> realizados;

public:

    void agregarSolicitud(int idLibro,
                          string usuario);

    void atenderSolicitud(AVL& arbol);

    void mostrarCola();

    bool procesarSolicitud(AVL& arbol,
                           string& mensaje);

    vector<Solicitud> obtenerCola();

    vector<Solicitud> obtenerRealizados();
};

#endif
