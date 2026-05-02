#pragma once
#include <vector>
#include "alumno_curso.h"

class AlumnoCursoVista {
public:
    static void mostrarLista(const std::vector<AlumnoCurso>& lista);

    // Pide al usuario que elija un alumno_id y curso_id
    static void pedirAsignacion(int& alumno_id, int& curso_id);
    static int pedirId();
};