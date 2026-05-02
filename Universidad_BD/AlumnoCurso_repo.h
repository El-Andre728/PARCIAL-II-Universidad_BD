#pragma once
#include <vector>
#include <libpq-fe.h>
#include "alumno_curso.h"

class AlumnoCursoRepo {
public:
    static std::vector<AlumnoCurso> listar(PGconn* conn);
    // Verifica si la asignacion ya existe antes de insertar
    static bool existeAsignacion(PGconn* conn, int alumno_id, int curso_id);
    static bool asignar(PGconn* conn, int alumno_id, int curso_id);
    static bool eliminar(PGconn* conn, int id);
};