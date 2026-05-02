#include "curso_vista.h"
#include "utiles.h"
#include <iostream>
#include <iomanip>

void CursoVista::mostrarLista(const std::vector<Curso>& lista) {
    if (lista.empty()) {
        std::cout << "No hay cursos registrados." << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(30) << "Nombre"
        << std::setw(15) << "Codigo"
        << std::endl;
    std::cout << std::string(50, '-') << std::endl;

    for (const Curso& c : lista) {
        std::cout << std::left
            << std::setw(5) << c.id
            << std::setw(30) << c.nombre
            << std::setw(15) << c.codigo
            << std::endl;
    }
    std::cout << std::endl;
}

Curso CursoVista::pedirDatos() {
    Curso c;

    c.nombre = pedirTexto("Nombre : ");
    c.codigo = pedirTexto("Codigo : ");
    return c;

}

int CursoVista::pedirId() {
    return pedirEntero("Ingrese el ID del curso: ");
}