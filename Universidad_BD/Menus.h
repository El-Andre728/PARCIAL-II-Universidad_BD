#pragma once
#include <libpq-fe.h>


class Menu {
public:
    static void menuPrincipal(PGconn* conn);
    static void menuAlumnos(PGconn* conn);
    static void menuCursos(PGconn* conn);
    static void menuSecciones(PGconn* conn);
    static void menuAlumnosCursos(PGconn* conn);
    static void menuAlumnosSeccion(PGconn* conn);
};