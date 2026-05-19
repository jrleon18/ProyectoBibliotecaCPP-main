#include "AVL.h"
#include "GestorArchivos.h"
#include "Interfaz.h"

#include <iostream>

using namespace std;

int main() {

    AVL arbol;

    GestorArchivos::cargarLibros(arbol);

    cout << "=================================" << endl;
    cout << "SISTEMA DE BIBLIOTECA" << endl;
    cout << "Libros cargados: "
         << arbol.obtenerLibros().size()
         << endl;
    cout << "Iniciando interfaz grafica..." << endl;
    cout << "=================================" << endl;

    Interfaz interfaz;

    interfaz.iniciar(arbol);

    return 0;
}
