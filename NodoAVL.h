#ifndef NODOAVL_H
#define NODOAVL_H

#include "Libro.h"

class NodoAVL {
public:
    Libro libro;

    NodoAVL* izq;
    NodoAVL* der;

    int altura;

    NodoAVL(Libro l) {
        libro = l;
        izq = nullptr;
        der = nullptr;
        altura = 1;
    }
};

#endif