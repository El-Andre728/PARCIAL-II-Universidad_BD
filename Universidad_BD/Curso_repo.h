#pragma once
#include <vector>
#include <libpq-fe.h>
#include "curso.h"

class CursoRepo {
public:
    static std::vector<Curso> listar(PGconn* conn);
    static bool insertar(PGconn* conn, const Curso& c);
    static bool actualizar(PGconn* conn, const Curso& c);
    static bool eliminar(PGconn* conn, int id);
};