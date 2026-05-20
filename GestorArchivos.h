#pragma once

#include "AVL.h"

class GestorArchivos {

public:

    static void cargarLibros(AVL& arbol);

    static void guardarLibros(AVL& arbol);
};
