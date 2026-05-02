#pragma once
#include <vector>
#include <libpq-fe.h>
#include "Alumno_Seccion.h"

class AlumnoSeccionRepo {
public:
    static std::vector<AlumnoSeccion> listar(PGconn* conn);
    static bool asignar(PGconn* conn, int alumno_id, int seccion_id);
    static bool modificar(PGconn* conn, int alumno_id, int seccion_id);
    static bool eliminar(PGconn* conn, int id);

	// Verifica si el alumno ya tiene una seccion asignada
    static bool existeSeccion(PGconn* conn, int alumno_id);
};