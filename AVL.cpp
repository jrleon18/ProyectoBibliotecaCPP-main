#include "AVL.h"
#include <vector>
using namespace std;

AVL::AVL() {
    raiz = nullptr;
}

void AVL::insertar(Libro libro) {
    raiz = insertar(raiz, libro);
}

NodoAVL* AVL::insertar(NodoAVL* nodo, Libro libro) {
    if (nodo == nullptr) {
        nodo = new NodoAVL(libro);
        return nodo;
    }

    if (libro.id < nodo->libro.id) {
        nodo->izq = insertar(nodo->izq, libro);
    } else if (libro.id > nodo->libro.id) {
        nodo->der = insertar(nodo->der, libro);
    } else {
        return nodo;
    }

    nodo->altura = 1 + std::max(altura(nodo->izq), altura(nodo->der));

    int bal = balance(nodo);

    if (bal > 1 && libro.id < nodo->izq->libro.id)
        return rotarDerecha(nodo);

    if (bal < -1 && libro.id > nodo->der->libro.id)
        return rotarIzquierda(nodo);

    if (bal > 1 && libro.id > nodo->izq->libro.id) {
        nodo->izq = rotarIzquierda(nodo->izq);
        return rotarDerecha(nodo);
    }

    if (bal < -1 && libro.id < nodo->der->libro.id) {
        nodo->der = rotarDerecha(nodo->der);
        return rotarIzquierda(nodo);
    }

    return nodo;
}

int AVL::altura(NodoAVL* n) {
    if (n == nullptr)
        return 0;
    return n->altura;
}

int AVL::balance(NodoAVL* n) {
    if (n == nullptr)
        return 0;
    return altura(n->izq) - altura(n->der);
}

NodoAVL* AVL::rotarDerecha(NodoAVL* y) {
    NodoAVL* x = y->izq;
    NodoAVL* T2 = x->der;

    x->der = y;
    y->izq = T2;

    y->altura = 1 + std::max(altura(y->izq), altura(y->der));
    x->altura = 1 + std::max(altura(x->izq), altura(x->der));

    return x;
}

NodoAVL* AVL::rotarIzquierda(NodoAVL* x) {
    NodoAVL* y = x->der;
    NodoAVL* T2 = y->izq;

    y->izq = x;
    x->der = T2;

    x->altura = 1 + std::max(altura(x->izq), altura(x->der));
    y->altura = 1 + std::max(altura(y->izq), altura(y->der));

    return y;
}

void AVL::mostrar() {
    mostrar(raiz);
}

void AVL::mostrar(NodoAVL* nodo) {

    if (nodo == nullptr)
        return;

    mostrar(nodo->izq);

    cout << nodo->libro.id
         << " - "
         << nodo->libro.titulo
         << endl;

    mostrar(nodo->der);
}

Libro* AVL::buscar(int id) {

    NodoAVL* encontrado = buscar(raiz, id);

    if (encontrado != nullptr)
        return &encontrado->libro;

    return nullptr;
}

NodoAVL* AVL::buscar(NodoAVL* nodo, int id) {
    if (nodo == nullptr)
        return nullptr;

    if (id == nodo->libro.id)
        return nodo;
    else if (id < nodo->libro.id)
        return buscar(nodo->izq, id);
    else
        return buscar(nodo->der, id);
}

void AVL::eliminar(int id) {

    raiz = eliminar(raiz, id);
}

NodoAVL* AVL::nodoMinimo(NodoAVL* nodo) {

    NodoAVL* actual = nodo;

    while (actual->izq != nullptr) {

        actual = actual->izq;
    }

    return actual;
}

NodoAVL* AVL::eliminar(NodoAVL* nodo,
                       int id) {

    if (nodo == nullptr)
        return nodo;

    // BUSCAR
    if (id < nodo->libro.id) {

        nodo->izq =
            eliminar(nodo->izq, id);
    }

    else if (id > nodo->libro.id) {

        nodo->der =
            eliminar(nodo->der, id);
    }

    // ENCONTRADO
    else {

        // UN HIJO O NINGUNO
        if (nodo->izq == nullptr ||
            nodo->der == nullptr) {

            NodoAVL* temp;

            if (nodo->izq)
                temp = nodo->izq;
            else
                temp = nodo->der;

            // SIN HIJOS
            if (temp == nullptr) {

                temp = nodo;

                nodo = nullptr;
            }
            else {

                *nodo = *temp;
            }

            delete temp;
        }

        // DOS HIJOS
        else {

            NodoAVL* temp =
                nodoMinimo(nodo->der);

            nodo->libro = temp->libro;

            nodo->der =
                eliminar(nodo->der,
                         temp->libro.id);
        }
    }

    if (nodo == nullptr)
        return nodo;

    // ACTUALIZAR ALTURA
    nodo->altura =
        1 + max(altura(nodo->izq),
                altura(nodo->der));

    // BALANCE
    int bal = balance(nodo);

    // IZQ IZQ
    if (bal > 1 &&
        balance(nodo->izq) >= 0)

        return rotarDerecha(nodo);

    // IZQ DER
    if (bal > 1 &&
        balance(nodo->izq) < 0) {

        nodo->izq =
            rotarIzquierda(nodo->izq);

        return rotarDerecha(nodo);
    }

    // DER DER
    if (bal < -1 &&
        balance(nodo->der) <= 0)

        return rotarIzquierda(nodo);

    // DER IZQ
    if (bal < -1 &&
        balance(nodo->der) > 0) {

        nodo->der =
            rotarDerecha(nodo->der);

        return rotarIzquierda(nodo);
    }

    return nodo;
}

vector<Libro> AVL::obtenerLibros() {

    vector<Libro> libros;

    obtenerLibros(raiz, libros);

    return libros;
}

void AVL::obtenerLibros(
    NodoAVL* nodo,
    vector<Libro>& libros) {

    if (nodo == nullptr)
        return;

    obtenerLibros(nodo->izq, libros);

    libros.push_back(nodo->libro);

    obtenerLibros(nodo->der, libros);
}

bool AVL::prestarLibro(int id) {

    Libro* libro = buscar(id);

    if (libro == nullptr)
        return false;

    if (!libro->disponible)
        return false;

    libro->disponible = false;

    return true;
}

bool AVL::devolverLibro(int id) {

    Libro* libro = buscar(id);

    if (libro == nullptr)
        return false;

    libro->disponible = true;

    return true;
}
