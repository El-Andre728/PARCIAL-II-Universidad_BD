#pragma once
#include <vector>
#include <libpq-fe.h>
#include "seccion.h"

class SeccionRepo {
public:
    static std::vector<Seccion> listar(PGconn* conn);
    static bool insertar(PGconn* conn, const Seccion& c);
    static bool actualizar(PGconn* conn, const Seccion& c);
    static bool eliminar(PGconn* conn, int id);
};