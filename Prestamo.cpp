#include "Prestamo.h"

#include <iostream>

void Prestamo::agregarSolicitud(
    int idLibro,
    string usuario) {

    Solicitud s;

    s.idLibro = idLibro;

    s.usuario = usuario;

    cola.push(s);
}

void Prestamo::atenderSolicitud(
    AVL& arbol) {

    if (cola.empty()) {

        cout << "No hay solicitudes"
             << endl;

        return;
    }

    Solicitud s = cola.front();

    cola.pop();

    bool exito =
        arbol.prestarLibro(s.idLibro);

    if (exito) {

        realizados.push_back(s);

        cout << "Prestamo realizado a "
             << s.usuario
             << endl;
    }
    else {

        cout << "Libro no disponible"
             << endl;
    }
}

bool Prestamo::procesarSolicitud(
    AVL& arbol,
    string& mensaje) {

    if (cola.empty()) {

        mensaje = "No hay solicitudes pendientes";

        return false;
    }

    Solicitud s = cola.front();

    cola.pop();

    bool exito =
        arbol.prestarLibro(s.idLibro);

    if (exito) {

        realizados.push_back(s);

        mensaje =
            "Prestamo realizado a " +
            s.usuario;
    }
    else {

        mensaje =
            "No se pudo prestar el libro " +
            to_string(s.idLibro);
    }

    return exito;
}

vector<Solicitud> Prestamo::obtenerCola() {

    vector<Solicitud> solicitudes;

    queue<Solicitud> copia = cola;

    while (!copia.empty()) {

        solicitudes.push_back(copia.front());

        copia.pop();
    }

    return solicitudes;
}

vector<Solicitud> Prestamo::obtenerRealizados() {

    return realizados;
}

void Prestamo::mostrarCola() {

    queue<Solicitud> copia = cola;

    while (!copia.empty()) {

        cout << copia.front().usuario
             << " -> Libro "
             << copia.front().idLibro
             << endl;

        copia.pop();
    }
}
