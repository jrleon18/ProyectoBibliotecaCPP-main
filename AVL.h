#ifndef AVL_H
#define AVL_H

#include "NodoAVL.h"
#include <iostream>
#include <vector>

using namespace std;

class AVL {

private:

    NodoAVL* raiz;

    int altura(NodoAVL* n);

    int balance(NodoAVL* n);

    NodoAVL* rotarDerecha(NodoAVL* y);

    NodoAVL* rotarIzquierda(NodoAVL* x);

    NodoAVL* insertar(NodoAVL* nodo,
                       Libro libro);

    void mostrar(NodoAVL* nodo);

    NodoAVL* buscar(NodoAVL* nodo,
                     int id);

    NodoAVL* eliminar(NodoAVL* nodo,
                       int id);

    NodoAVL* nodoMinimo(NodoAVL* nodo);

    void obtenerLibros(
    NodoAVL* nodo,
    vector<Libro>& libros);

public:

    AVL();

    void insertar(Libro libro);

    void mostrar();

    Libro* buscar(int id);

    void eliminar(int id);

    vector<Libro> obtenerLibros();

    bool prestarLibro(int id);

    bool devolverLibro(int id);

};

#endif