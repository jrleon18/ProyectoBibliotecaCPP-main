#include "GestorArchivos.h"

#include <fstream>
#include <vector>
#include <iostream>

using namespace std;

void GestorArchivos::cargarLibros(
    AVL& arbol) {

    ifstream archivo("libros.txt");

    if (!archivo.is_open()) {

        cout << "No se pudo abrir libros.txt"
             << endl;

        return;
    }

    Libro l;

    while (archivo
            >> l.id
            >> l.titulo
            >> l.autor
            >> l.categoria) {

        l.disponible = true;

        arbol.insertar(l);
    }

    archivo.close();

    cout << "Libros cargados"
         << endl;
}

void GestorArchivos::guardarLibros(
    AVL& arbol) {

    ofstream archivo("libros.txt");

    if (!archivo.is_open()) {

        cout << "Error al guardar archivo"
             << endl;

        return;
    }

    vector<Libro> libros =
        arbol.obtenerLibros();

    for (Libro libro : libros) {

        archivo
            << libro.id << " "
            << libro.titulo << " "
            << libro.autor << " "
            << libro.categoria
            << endl;
    }

    archivo.close();

    cout << "Libros guardados"
         << endl;
}