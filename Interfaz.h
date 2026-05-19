#ifndef INTERFAZ_H
#define INTERFAZ_H

#include "miniwin.h"
#include "AVL.h"
#include "Prestamo.h"
#include "GrafoLibros.h"
#include <string>
#include <vector>

using namespace miniwin;


class Interfaz {

private:

    int pantalla;

    int campoActivo;

    string entradaBuscar;

    string entradaNuevoId;

    string entradaNuevoTitulo;

    string entradaNuevoAutor;

    string entradaNuevoCategoria;

    string entradaPrestamoId;

    string entradaPrestamoUsuario;

    string entradaRecomendarId;

    string entradaDevolverId;

    string entradaEditarId;

    string entradaEditarTitulo;

    string entradaEditarAutor;

    string entradaEditarCategoria;

    string entradaEliminarId;

    string mensaje;

    Libro resultadoBusqueda;

    bool hayResultado;

    vector<string> recomendaciones;

    vector<Libro> libros;

    int pagina;

    int librosPorPagina;

    bool mouseAnterior;

    Prestamo prestamos;

    GrafoLibros grafo;

    void recargarDatos(AVL& arbol,
                       bool reconstruirGrafo = true);

    void procesarTecla(int teclaPresionada);

    void dibujarMarco();

    void dibujarInicio();

    void dibujarBuscar(AVL& arbol);

    void dibujarCatalogo();

    void dibujarAgregar(AVL& arbol);

    void dibujarPrestamos(AVL& arbol);

    void dibujarRecomendaciones(AVL& arbol);

    void dibujarDevolucion(AVL& arbol);

    void dibujarActualizar(AVL& arbol);

    void dibujarEliminar(AVL& arbol);

public:

    Interfaz();

    void iniciar(AVL& arbol);
};
#endif
