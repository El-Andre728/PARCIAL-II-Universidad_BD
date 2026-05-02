#pragma once
#include <libpq-fe.h>

class AlumnoCursoControl {
public:
    static void listar(PGconn* conn);
    static void asignar(PGconn* conn);
    static void eliminar(PGconn* conn);
};