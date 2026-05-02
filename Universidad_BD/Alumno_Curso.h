#pragma once
#include <string>

struct AlumnoCurso {
    int id;
    int alumno_id;
    int curso_id;
    // Estos campos son solo para mostrar en pantalla,
    // vienen del JOIN con alumnos y cursos
    std::string alumno_nombre;
    std::string curso_nombre;
};