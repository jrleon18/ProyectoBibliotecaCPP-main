#include "GrafoLibros.h"

#include <iostream>
#include <queue>
#include <stack>
#include <set>
#include <algorithm>

void GrafoLibros::agregarRelacion(
    string libro1,
    string libro2) {

    relaciones[libro1].push_back(libro2);
}

void GrafoLibros::mostrarRelaciones(
    string libro) {

    cout << "Relacionados con "
         << libro
         << ":"
         << endl;

    for (string relacionado :
         relaciones[libro]) {

        cout << relacionado << endl;
    }
}

void GrafoLibros::BFS(string inicio) {

    queue<string> q;

    set<string> visitados;

    q.push(inicio);

    visitados.insert(inicio);

    while (!q.empty()) {

        string actual = q.front();

        q.pop();

        cout << actual << endl;

        for (string vecino :
             relaciones[actual]) {

            if (visitados.count(vecino) == 0) {

                q.push(vecino);

                visitados.insert(vecino);
            }
        }
    }
}

void GrafoLibros::DFS(string inicio) {

    set<string> visitados;

    stack<string> pila;

    pila.push(inicio);

    while (!pila.empty()) {

        string actual = pila.top();

        pila.pop();

        // SI NO HA SIDO VISITADO
        if (visitados.count(actual) == 0) {

            cout << actual << endl;

            visitados.insert(actual);

            // RECORRER VECINOS
            for (string vecino :
                 relaciones[actual]) {

                if (visitados.count(vecino) == 0) {

                    pila.push(vecino);
                }
            }
        }
    }
}

vector<string> GrafoLibros::obtenerRelacionados(
    string libro,
    int limite) {

    vector<string> recomendados;

    if (relaciones.count(libro) == 0)
        return recomendados;

    for (string relacionado :
         relaciones[libro]) {

        if (find(recomendados.begin(),
                 recomendados.end(),
                 relacionado) == recomendados.end()) {

            recomendados.push_back(relacionado);
        }

        if ((int)recomendados.size() >= limite)
            break;
    }

    return recomendados;
}

void GrafoLibros::generarRelaciones(
    vector<Libro> libros) {

    for (size_t i = 0;
         i < libros.size();
         i++) {

        for (size_t j = i + 1;
             j < libros.size();
             j++) {

            // MISMA CATEGORIA
            if (libros[i].categoria ==
                libros[j].categoria) {

                agregarRelacion(
                    libros[i].titulo,
                    libros[j].titulo);

                agregarRelacion(
                    libros[j].titulo,
                    libros[i].titulo);
            }
        }
    }
}
