#include "Interfaz.h"
#include "GestorArchivos.h"
#include <algorithm>
#include <sstream>

using namespace std;
using namespace miniwin;

namespace {

const int ANCHO = 1000;
const int ALTO = 680;
const int MENU_ANCHO = 210;

bool dentro(int x, int y, int x1, int y1, int x2, int y2) {
    return x >= x1 && x <= x2 && y >= y1 && y <= y2;
}

string corto(string texto, int maximo) {
    if ((int)texto.size() <= maximo)
        return texto;
    return texto.substr(0, maximo - 3) + "...";
}

void caja(int x1, int y1, int x2, int y2, int r, int g, int b) {
    color_rgb(r, g, b);
    rectangulo_lleno(x1, y1, x2, y2);
}

void borde(int x1, int y1, int x2, int y2, int r, int g, int b) {
    color_rgb(r, g, b);
    rectangulo(x1, y1, x2, y2);
}

void etiqueta(int x, int y, string textoLinea, int r = 30, int g = 36, int b = 44) {
    color_rgb(r, g, b);
    texto(x, y, textoLinea);
}

bool boton(int x1, int y1, int x2, int y2, string textoBoton, bool activo, bool click) {
    if (activo)
        caja(x1, y1, x2, y2, 37, 99, 235);
    else
        caja(x1, y1, x2, y2, 231, 237, 246);

    borde(x1, y1, x2, y2, 178, 190, 205);

    if (activo)
        etiqueta(x1 + 16, y1 + 15, textoBoton, 255, 255, 255);
    else
        etiqueta(x1 + 16, y1 + 15, textoBoton, 31, 41, 55);

    if (!click)
        return false;

    return dentro((int)raton_x(), (int)raton_y(), x1, y1, x2, y2);
}

bool campoTexto(int id, int activo, int x1, int y1, int x2, int y2,
                string label, string valor, bool click) {
    etiqueta(x1, y1 - 20, label, 71, 85, 105);

    caja(x1, y1, x2, y2, 255, 255, 255);

    if (id == activo)
        borde(x1, y1, x2, y2, 37, 99, 235);
    else
        borde(x1, y1, x2, y2, 203, 213, 225);

    string visible = valor;
    if (id == activo)
        visible += "_";

    etiqueta(x1 + 12, y1 + 14, corto(visible, (x2 - x1) / 8), 15, 23, 42);

    if (!click)
        return false;

    return dentro((int)raton_x(), (int)raton_y(), x1, y1, x2, y2);
}

string estadoLibro(bool disponible) {
    return disponible ? "Disponible" : "Prestado";
}

}

Interfaz::Interfaz() {
    pantalla = 0;
    campoActivo = 0;
    entradaBuscar = "";
    entradaNuevoId = "";
    entradaNuevoTitulo = "";
    entradaNuevoAutor = "";
    entradaNuevoCategoria = "";
    entradaPrestamoId = "";
    entradaPrestamoUsuario = "";
    entradaRecomendarId = "";
    entradaDevolverId = "";
    entradaEditarId = "";
    entradaEditarTitulo = "";
    entradaEditarAutor = "";
    entradaEditarCategoria = "";
    entradaEliminarId = "";
    mensaje = "Sistema listo";
    hayResultado = false;
    pagina = 0;
    librosPorPagina = 14;
    mouseAnterior = false;
}

void Interfaz::recargarDatos(AVL& arbol,
                             bool reconstruirGrafo) {
    libros = arbol.obtenerLibros();
    if (reconstruirGrafo) {
        grafo = GrafoLibros();
        grafo.generarRelaciones(libros);
    }
}

void Interfaz::procesarTecla(int teclaPresionada) {
    if (teclaPresionada == NINGUNA)
        return;

    if (teclaPresionada == ESCAPE) {
        pantalla = 0;
        campoActivo = 0;
        return;
    }

    string* destino = nullptr;

    if (campoActivo == 1) destino = &entradaBuscar;
    if (campoActivo == 2) destino = &entradaNuevoId;
    if (campoActivo == 3) destino = &entradaNuevoTitulo;
    if (campoActivo == 4) destino = &entradaNuevoAutor;
    if (campoActivo == 5) destino = &entradaNuevoCategoria;
    if (campoActivo == 6) destino = &entradaPrestamoId;
    if (campoActivo == 7) destino = &entradaPrestamoUsuario;
    if (campoActivo == 8) destino = &entradaRecomendarId;
    if (campoActivo == 9) destino = &entradaDevolverId;
    if (campoActivo == 10) destino = &entradaEditarId;
    if (campoActivo == 11) destino = &entradaEditarTitulo;
    if (campoActivo == 12) destino = &entradaEditarAutor;
    if (campoActivo == 13) destino = &entradaEditarCategoria;
    if (campoActivo == 14) destino = &entradaEliminarId;

    if (destino == nullptr)
        return;

    bool campoNumerico =
        campoActivo == 1 ||
        campoActivo == 2 ||
        campoActivo == 6 ||
        campoActivo == 8 ||
        campoActivo == 9 ||
        campoActivo == 10 ||
        campoActivo == 14;

    if (teclaPresionada == 8) {
        if (!destino->empty())
            destino->pop_back();
        return;
    }

    if (teclaPresionada == ESPACIO && !campoNumerico) {
        *destino += "_";
        return;
    }

    if (teclaPresionada >= '0' && teclaPresionada <= '9') {
        *destino += char(teclaPresionada);
        return;
    }

    if (!campoNumerico &&
        teclaPresionada >= 'A' &&
        teclaPresionada <= 'Z') {

        *destino += char(teclaPresionada);
    }
}

void Interfaz::dibujarMarco() {
    caja(0, 0, ANCHO, ALTO, 246, 248, 251);
    caja(0, 0, MENU_ANCHO, ALTO, 15, 23, 42);

    etiqueta(26, 26, "BIBLIOTECA", 255, 255, 255);
    etiqueta(26, 50, "Gestion con AVL y grafos", 203, 213, 225);

    etiqueta(240, 30, "Panel de biblioteca", 15, 23, 42);
    etiqueta(240, 56, mensaje, 71, 85, 105);
}

void Interfaz::dibujarInicio() {
    etiqueta(240, 100, "Resumen general", 15, 23, 42);

    caja(240, 135, 460, 225, 255, 255, 255);
    borde(240, 135, 460, 225, 226, 232, 240);
    etiqueta(260, 158, "Libros cargados", 71, 85, 105);
    etiqueta(260, 190, to_string(libros.size()), 37, 99, 235);

    int disponibles = 0;
    for (Libro libro : libros)
        if (libro.disponible)
            disponibles++;

    caja(490, 135, 710, 225, 255, 255, 255);
    borde(490, 135, 710, 225, 226, 232, 240);
    etiqueta(510, 158, "Disponibles", 71, 85, 105);
    etiqueta(510, 190, to_string(disponibles), 22, 163, 74);

    caja(740, 135, 960, 225, 255, 255, 255);
    borde(740, 135, 960, 225, 226, 232, 240);
    etiqueta(760, 158, "Prestamos hechos", 71, 85, 105);
    etiqueta(760, 190, to_string(prestamos.obtenerRealizados().size()), 217, 119, 6);

    etiqueta(240, 275, "Ultimos libros en catalogo", 15, 23, 42);
    int y = 315;
    for (int i = 0; i < (int)libros.size() && i < 8; i++) {
        etiqueta(250, y, to_string(libros[i].id) + "  " + corto(libros[i].titulo, 42), 30, 41, 59);
        etiqueta(760, y, estadoLibro(libros[i].disponible), libros[i].disponible ? 22 : 185, libros[i].disponible ? 101 : 28, libros[i].disponible ? 52 : 28);
        y += 30;
    }
}

void Interfaz::dibujarBuscar(AVL& arbol) {
    etiqueta(240, 105, "Buscar libro por ID", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(1, campoActivo, 240, 155, 500, 195, "ID del libro", entradaBuscar, click))
        campoActivo = 1;

    if (boton(525, 155, 675, 195, "Buscar", false, click) && !entradaBuscar.empty()) {
        Libro* libro = arbol.buscar(stoi(entradaBuscar));
        hayResultado = libro != nullptr;
        if (hayResultado) {
            resultadoBusqueda = *libro;
            mensaje = "Libro encontrado";
        }
        else {
            mensaje = "No se encontro un libro con ese ID";
        }
    }

    caja(240, 235, 930, 440, 255, 255, 255);
    borde(240, 235, 930, 440, 226, 232, 240);

    if (hayResultado) {
        etiqueta(265, 265, "ID: " + to_string(resultadoBusqueda.id), 37, 99, 235);
        etiqueta(265, 305, "Titulo: " + corto(resultadoBusqueda.titulo, 70));
        etiqueta(265, 345, "Autor: " + corto(resultadoBusqueda.autor, 70));
        etiqueta(265, 385, "Categoria: " + corto(resultadoBusqueda.categoria, 62));
        etiqueta(720, 265, estadoLibro(resultadoBusqueda.disponible),
                 resultadoBusqueda.disponible ? 22 : 185,
                 resultadoBusqueda.disponible ? 101 : 28,
                 resultadoBusqueda.disponible ? 52 : 28);
    }
    else {
        etiqueta(265, 315, "Ingrese un ID y presione Buscar.");
    }
}

void Interfaz::dibujarCatalogo() {
    etiqueta(240, 105, "Catalogo de libros", 15, 23, 42);

    int inicio = pagina * librosPorPagina;
    int fin = min(inicio + librosPorPagina, (int)libros.size());

    caja(240, 140, 960, 570, 255, 255, 255);
    borde(240, 140, 960, 570, 226, 232, 240);

    etiqueta(260, 165, "ID", 100, 116, 139);
    etiqueta(340, 165, "Titulo", 100, 116, 139);
    etiqueta(745, 165, "Categoria", 100, 116, 139);
    etiqueta(875, 165, "Estado", 100, 116, 139);

    int y = 200;
    for (int i = inicio; i < fin; i++) {
        etiqueta(260, y, to_string(libros[i].id), 30, 41, 59);
        etiqueta(340, y, corto(libros[i].titulo, 42), 30, 41, 59);
        etiqueta(745, y, corto(libros[i].categoria, 13), 71, 85, 105);
        etiqueta(875, y, estadoLibro(libros[i].disponible),
                 libros[i].disponible ? 22 : 185,
                 libros[i].disponible ? 101 : 28,
                 libros[i].disponible ? 52 : 28);
        y += 26;
    }

    bool click = raton_boton_izq() && !mouseAnterior;
    if (boton(650, 595, 790, 635, "Anterior", false, click) && pagina > 0)
        pagina--;

    if (boton(810, 595, 950, 635, "Siguiente", false, click) && fin < (int)libros.size())
        pagina++;

    etiqueta(250, 610, "Pagina " + to_string(pagina + 1), 71, 85, 105);
}

void Interfaz::dibujarAgregar(AVL& arbol) {
    etiqueta(240, 105, "Agregar libro", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(2, campoActivo, 240, 155, 500, 195, "ID", entradaNuevoId, click)) campoActivo = 2;
    if (campoTexto(3, campoActivo, 240, 235, 720, 275, "Titulo", entradaNuevoTitulo, click)) campoActivo = 3;
    if (campoTexto(4, campoActivo, 240, 315, 720, 355, "Autor", entradaNuevoAutor, click)) campoActivo = 4;
    if (campoTexto(5, campoActivo, 240, 395, 720, 435, "Categoria", entradaNuevoCategoria, click)) campoActivo = 5;

    if (boton(240, 475, 420, 520, "Guardar libro", false, click)) {
        if (entradaNuevoId.empty() || entradaNuevoTitulo.empty() ||
            entradaNuevoAutor.empty() || entradaNuevoCategoria.empty()) {
            mensaje = "Complete todos los campos del libro";
        }
        else if (arbol.buscar(stoi(entradaNuevoId)) != nullptr) {
            mensaje = "Ya existe un libro con ese ID";
        }
        else {
            Libro nuevo;
            nuevo.id = stoi(entradaNuevoId);
            nuevo.titulo = entradaNuevoTitulo;
            nuevo.autor = entradaNuevoAutor;
            nuevo.categoria = entradaNuevoCategoria;
            nuevo.disponible = true;
            arbol.insertar(nuevo);
            GestorArchivos::guardarLibros(arbol);
            recargarDatos(arbol, false);
            entradaNuevoId = "";
            entradaNuevoTitulo = "";
            entradaNuevoAutor = "";
            entradaNuevoCategoria = "";
            mensaje = "Libro agregado y guardado";
        }
    }
}

void Interfaz::dibujarPrestamos(AVL& arbol) {
    etiqueta(240, 105, "Prestamos de usuarios", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(6, campoActivo, 240, 155, 420, 195, "ID del libro", entradaPrestamoId, click)) campoActivo = 6;
    if (campoTexto(7, campoActivo, 450, 155, 710, 195, "Usuario", entradaPrestamoUsuario, click)) campoActivo = 7;

    if (boton(735, 155, 895, 195, "Agregar", false, click)) {
        if (entradaPrestamoId.empty() || entradaPrestamoUsuario.empty()) {
            mensaje = "Ingrese ID y usuario";
        }
        else {
            prestamos.agregarSolicitud(stoi(entradaPrestamoId), entradaPrestamoUsuario);
            mensaje = "Solicitud agregada a la cola";
            entradaPrestamoId = "";
            entradaPrestamoUsuario = "";
        }
    }

    if (boton(735, 215, 895, 255, "Procesar", false, click)) {
        string respuesta;
        prestamos.procesarSolicitud(arbol, respuesta);
        recargarDatos(arbol, false);
        mensaje = respuesta;
    }

    caja(240, 295, 565, 595, 255, 255, 255);
    borde(240, 295, 565, 595, 226, 232, 240);
    etiqueta(260, 320, "Solicitudes pendientes", 15, 23, 42);

    vector<Solicitud> cola = prestamos.obtenerCola();
    int y = 360;
    for (int i = 0; i < (int)cola.size() && i < 8; i++) {
        etiqueta(260, y, cola[i].usuario + " -> Libro " + to_string(cola[i].idLibro), 30, 41, 59);
        y += 28;
    }
    if (cola.empty())
        etiqueta(260, 365, "No hay solicitudes en cola", 100, 116, 139);

    caja(600, 295, 930, 595, 255, 255, 255);
    borde(600, 295, 930, 595, 226, 232, 240);
    etiqueta(620, 320, "Prestamos realizados", 15, 23, 42);

    vector<Solicitud> hechos = prestamos.obtenerRealizados();
    y = 360;
    for (int i = max(0, (int)hechos.size() - 8); i < (int)hechos.size(); i++) {
        etiqueta(620, y, hechos[i].usuario + " <- Libro " + to_string(hechos[i].idLibro), 30, 41, 59);
        y += 28;
    }
    if (hechos.empty())
        etiqueta(620, 365, "Aun no se procesan prestamos", 100, 116, 139);
}

void Interfaz::dibujarRecomendaciones(AVL& arbol) {
    etiqueta(240, 105, "Recomendaciones por libro", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(8, campoActivo, 240, 155, 500, 195, "ID base", entradaRecomendarId, click))
        campoActivo = 8;

    if (boton(525, 155, 715, 195, "Recomendar", false, click) && !entradaRecomendarId.empty()) {
        Libro* base = arbol.buscar(stoi(entradaRecomendarId));
        recomendaciones.clear();
        if (base == nullptr) {
            mensaje = "No existe el libro base";
        }
        else {
            for (Libro libro : libros) {
                if (libro.id != base->id &&
                    libro.categoria == base->categoria) {

                    recomendaciones.push_back(libro.titulo);
                }

                if ((int)recomendaciones.size() >= 10)
                    break;
            }

            mensaje = "Recomendaciones para " + corto(base->titulo, 35);
            if (recomendaciones.empty())
                mensaje = "No hay libros relacionados por categoria";
        }
    }

    caja(240, 240, 930, 575, 255, 255, 255);
    borde(240, 240, 930, 575, 226, 232, 240);
    etiqueta(265, 270, "Libros sugeridos", 15, 23, 42);

    int y = 315;
    for (int i = 0; i < (int)recomendaciones.size(); i++) {
        etiqueta(270, y, to_string(i + 1) + ". " + corto(recomendaciones[i], 72), 30, 41, 59);
        y += 30;
    }

    if (recomendaciones.empty())
        etiqueta(270, 320, "Busque un ID para ver libros de la misma categoria.", 100, 116, 139);
}

void Interfaz::dibujarDevolucion(AVL& arbol) {
    etiqueta(240, 105, "Devolver libro", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(9, campoActivo, 240, 155, 500, 195, "ID del libro", entradaDevolverId, click))
        campoActivo = 9;

    if (boton(525, 155, 705, 195, "Devolver", false, click) && !entradaDevolverId.empty()) {
        Libro* libro = arbol.buscar(stoi(entradaDevolverId));
        if (libro == nullptr) {
            mensaje = "No existe ese libro";
        }
        else {
            arbol.devolverLibro(stoi(entradaDevolverId));
            recargarDatos(arbol, false);
            mensaje = "Libro marcado como disponible";
            entradaDevolverId = "";
        }
    }

    etiqueta(240, 250, "Esta accion cambia el estado del libro a Disponible.", 71, 85, 105);
}

void Interfaz::dibujarActualizar(AVL& arbol) {
    etiqueta(240, 105, "Actualizar libro", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(10, campoActivo, 240, 155, 500, 195, "ID a actualizar", entradaEditarId, click)) campoActivo = 10;

    if (boton(525, 155, 675, 195, "Cargar", false, click) && !entradaEditarId.empty()) {
        Libro* libro = arbol.buscar(stoi(entradaEditarId));
        if (libro == nullptr) {
            mensaje = "No existe un libro con ese ID";
            entradaEditarTitulo = "";
            entradaEditarAutor = "";
            entradaEditarCategoria = "";
        }
        else {
            entradaEditarTitulo = libro->titulo;
            entradaEditarAutor = libro->autor;
            entradaEditarCategoria = libro->categoria;
            mensaje = "Libro cargado para actualizar";
        }
    }

    if (campoTexto(11, campoActivo, 240, 245, 720, 285, "Nuevo titulo", entradaEditarTitulo, click)) campoActivo = 11;
    if (campoTexto(12, campoActivo, 240, 325, 720, 365, "Nuevo autor", entradaEditarAutor, click)) campoActivo = 12;
    if (campoTexto(13, campoActivo, 240, 405, 720, 445, "Nueva categoria", entradaEditarCategoria, click)) campoActivo = 13;

    if (boton(240, 485, 450, 530, "Guardar cambios", false, click)) {
        Libro* libro = nullptr;

        if (!entradaEditarId.empty())
            libro = arbol.buscar(stoi(entradaEditarId));

        if (libro == nullptr) {
            mensaje = "Cargue primero un libro valido";
        }
        else if (entradaEditarTitulo.empty() ||
                 entradaEditarAutor.empty() ||
                 entradaEditarCategoria.empty()) {

            mensaje = "Complete titulo, autor y categoria";
        }
        else {
            libro->titulo = entradaEditarTitulo;
            libro->autor = entradaEditarAutor;
            libro->categoria = entradaEditarCategoria;

            GestorArchivos::guardarLibros(arbol);
            recargarDatos(arbol, false);
            recomendaciones.clear();
            hayResultado = false;
            mensaje = "Libro actualizado y guardado";
        }
    }

    etiqueta(240, 580, "El ID no se cambia porque es la clave del arbol AVL.", 100, 116, 139);
}

void Interfaz::dibujarEliminar(AVL& arbol) {
    etiqueta(240, 105, "Eliminar libro", 15, 23, 42);

    bool click = raton_boton_izq() && !mouseAnterior;
    if (campoTexto(14, campoActivo, 240, 155, 500, 195, "ID a eliminar", entradaEliminarId, click))
        campoActivo = 14;

    if (!entradaEliminarId.empty()) {
        Libro* libro = arbol.buscar(stoi(entradaEliminarId));

        caja(240, 240, 820, 385, 255, 255, 255);
        borde(240, 240, 820, 385, 226, 232, 240);

        if (libro == nullptr) {
            etiqueta(265, 305, "No existe un libro con ese ID", 185, 28, 28);
        }
        else {
            etiqueta(265, 270, "Libro seleccionado", 15, 23, 42);
            etiqueta(265, 310, "Titulo: " + corto(libro->titulo, 58));
            etiqueta(265, 345, "Categoria: " + corto(libro->categoria, 50), 71, 85, 105);
        }
    }

    if (boton(525, 155, 705, 195, "Eliminar", false, click) && !entradaEliminarId.empty()) {
        Libro* libro = arbol.buscar(stoi(entradaEliminarId));
        if (libro == nullptr) {
            mensaje = "No existe un libro con ese ID";
        }
        else {
            arbol.eliminar(stoi(entradaEliminarId));
            GestorArchivos::guardarLibros(arbol);
            recargarDatos(arbol, false);
            recomendaciones.clear();
            hayResultado = false;
            entradaEliminarId = "";
            mensaje = "Libro eliminado y archivo actualizado";
        }
    }

    etiqueta(240, 450, "Revise el ID antes de eliminar: esta accion se guarda en libros.txt.", 100, 116, 139);
}

void Interfaz::iniciar(AVL& arbol) {
    recargarDatos(arbol, false);
    vredimensiona(ANCHO, ALTO);

    while (true) {
        bool click = raton_boton_izq() && !mouseAnterior;

        borra();
        dibujarMarco();

        if (boton(24, 95, 185, 137, "Inicio", pantalla == 0, click)) pantalla = 0;
        if (boton(24, 150, 185, 192, "Buscar ID", pantalla == 1, click)) pantalla = 1;
        if (boton(24, 205, 185, 247, "Catalogo", pantalla == 2, click)) pantalla = 2;
        if (boton(24, 260, 185, 302, "Agregar", pantalla == 3, click)) pantalla = 3;
        if (boton(24, 315, 185, 357, "Prestamos", pantalla == 4, click)) pantalla = 4;
        if (boton(24, 370, 185, 412, "Recomendar", pantalla == 5, click)) pantalla = 5;
        if (boton(24, 425, 185, 467, "Devolver", pantalla == 6, click)) pantalla = 6;
        if (boton(24, 480, 185, 522, "Actualizar", pantalla == 7, click)) pantalla = 7;
        if (boton(24, 535, 185, 577, "Eliminar", pantalla == 8, click)) pantalla = 8;

        if (boton(24, 620, 185, 660, "Salir", false, click)) {
            vcierra();
            return;
        }

        if (click && raton_x() > MENU_ANCHO)
            campoActivo = 0;

        if (pantalla == 0) dibujarInicio();
        if (pantalla == 1) dibujarBuscar(arbol);
        if (pantalla == 2) dibujarCatalogo();
        if (pantalla == 3) dibujarAgregar(arbol);
        if (pantalla == 4) dibujarPrestamos(arbol);
        if (pantalla == 5) dibujarRecomendaciones(arbol);
        if (pantalla == 6) dibujarDevolucion(arbol);
        if (pantalla == 7) dibujarActualizar(arbol);
        if (pantalla == 8) dibujarEliminar(arbol);

        procesarTecla(tecla());

        mouseAnterior = raton_boton_izq();
        refresca();
        espera(12);
    }
}
