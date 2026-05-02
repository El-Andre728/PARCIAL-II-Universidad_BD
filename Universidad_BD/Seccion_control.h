#pragma once
#include <libpq-fe.h>

class SeccionControl {
public:
    static void listar(PGconn* conn);
    static void insertar(PGconn* conn);
    static void actualizar(PGconn* conn);
    static void eliminar(PGconn* conn);
};