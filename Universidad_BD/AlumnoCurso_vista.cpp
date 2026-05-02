#include "AlumnoCurso_vista.h"
#include "utiles.h"
#include <iostream>
#include <iomanip>

void AlumnoCursoVista::mostrarLista(const std::vector<AlumnoCurso>& lista) {
    if (lista.empty()) {
        std::cout << "No hay asignaciones registradas." << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << std::left
        << std::setw(5) << "ID"
        << std::setw(30) << "Alumno"
        << std::setw(30) << "Curso"
        << std::endl;
    std::cout << std::string(65, '-') << std::endl;

    for (const AlumnoCurso& ac : lista) {
        std::cout << std::left
            << std::setw(5) << ac.id
            << std::setw(30) << ac.alumno_nombre
            << std::setw(30) << ac.curso_nombre
            << std::endl;
    }
    std::cout << std::endl;
}

void AlumnoCursoVista::pedirAsignacion(int& alumno_id, int& curso_id) {
    // Los parametros son referencias: el controlador pasa dos variables
    // y esta funcion las llena directamente sin necesidad de devolver nada
    alumno_id = pedirEntero("ID del alumno : ");
    curso_id = pedirEntero("ID del curso  : ");

}

int AlumnoCursoVista::pedirId() {
    return pedirEntero("Ingrese el ID de la asignacion: ");
}