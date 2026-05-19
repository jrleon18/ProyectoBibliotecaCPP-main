#ifndef LIBRO_H
#define LIBRO_H

#include <string>

using namespace std;

class Libro {
public:
    int id;
    string titulo;
    string autor;
    string categoria;
    bool disponible;
};

#endif