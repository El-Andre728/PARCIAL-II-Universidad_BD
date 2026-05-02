#include "Seccion_vista.h"
#include "utiles.h"
#include <iostream>
#include <iomanip>

void SeccionVista::mostrarLista(const std::vector<Seccion>& lista) {
    if (lista.empty()) {
        std::cout << "No hay secciones registradas." << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(30) << "Nombre"
        << std::setw(15) << "Jornada"
        << std::endl;
    std::cout << std::string(50, '-') << std::endl;

    for (const Seccion& s : lista) {
        std::cout << std::left
            << std::setw(5) << s.id
            << std::setw(30) << s.nombre
            << std::setw(15) << s.jornada
            << std::endl;
    }
    std::cout << std::endl;
}

Seccion SeccionVista::pedirDatos() {
    Seccion s;
    s.nombre = pedirTexto("Nombre  : ");
    s.jornada = pedirTexto("Jornada : ");
    return s;
}

int SeccionVista::pedirId() {
    return pedirEntero("Ingrese el ID de la seccion: ");
}