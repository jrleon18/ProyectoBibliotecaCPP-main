#ifndef GRAFOLIBROS_H
#define GRAFOLIBROS_H

#include <map>
#include <vector>
#include <string>
#include "libro.h"


using namespace std;

class GrafoLibros {

private:

    map<string, vector<string>> relaciones;

public:

    void agregarRelacion(string libro1,
                         string libro2);

    void mostrarRelaciones(string libro);
    void BFS(string inicio);
    void DFS(string inicio);
    vector<string> obtenerRelacionados(string libro,
                                       int limite);
    void generarRelaciones(
    vector<Libro> libros);
};

#endif
