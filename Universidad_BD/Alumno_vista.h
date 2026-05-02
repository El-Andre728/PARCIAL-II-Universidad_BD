#pragma once
#include <vector>
#include "alumno.h"

class AlumnoVista {
public:
    // Imprime la tabla completa de alumnos en consola
    static void mostrarLista(const std::vector<Alumno>& lista);

    // Pide al usuario los datos de un alumno nuevo y los devuelve en un struct
    static Alumno pedirDatos();

    // Pide solo el id, usado para modificar o eliminar
    static int pedirId();
};
