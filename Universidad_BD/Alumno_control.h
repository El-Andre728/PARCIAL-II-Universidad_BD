#pragma once
#include <libpq-fe.h>  // para PGconn*

class AlumnoControl {
public:
    // Cada funcion corresponde a una opcion del submenu de alumnos
    static void listar(PGconn* conn);
    static void insertar(PGconn* conn);
    static void actualizar(PGconn* conn);
    static void eliminar(PGconn* conn);
};
