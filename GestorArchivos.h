#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H

#include "AVL.h"

class GestorArchivos {

public:

    static void cargarLibros(AVL& arbol);

    static void guardarLibros(AVL& arbol);
};

#endif