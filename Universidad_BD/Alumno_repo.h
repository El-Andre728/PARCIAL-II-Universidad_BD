#pragma once
#include <vector>
#include <libpq-fe.h>
#include "Alumno.h"

class AlumnoRepo{
public:
    // Recibe la conexion activa y devuelve todos los alumnos con JOIN
    static std::vector<Alumno> listar(PGconn * conn);

    // Recibe la conexion y un alumno con los datos a insertar
    static bool insertar(PGconn* conn, const Alumno& a);

    // Recibe la conexion y el alumno con id y datos actualizados
    static bool actualizar(PGconn* conn, const Alumno& a);

    // Recibe la conexion y el id del alumno a eliminar
    static bool eliminar(PGconn* conn, int id);
};