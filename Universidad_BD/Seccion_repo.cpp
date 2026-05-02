#include "Seccion_repo.h"
#include <iostream>

std::vector<Seccion> SeccionRepo::listar(PGconn* conn) {
    std::vector<Seccion> lista;

    // Query simple, cursos no tiene JOINs necesarios para el listado
    PGresult* res = PQexec(conn, "SELECT id, nombre, jornada FROM secciones ORDER BY id");

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Error al listar secciones: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return lista;
    }

    int filas = PQntuples(res);
    for (int i = 0; i < filas; i++) {
        Seccion s;
        s.id = std::stoi(PQgetvalue(res, i, 0));
        s.nombre = PQgetvalue(res, i, 1);
        s.jornada = PQgetvalue(res, i, 2);
        lista.push_back(s);
    }

    PQclear(res);
    return lista;
}

bool SeccionRepo::insertar(PGconn* conn, const Seccion& s) {
    const char* sql = "INSERT INTO secciones (nombre, jornada) VALUES ($1, $2)";
    const char* params[2] = { s.nombre.c_str(), s.jornada.c_str() };

    PGresult* res = PQexecParams(conn, sql, 2, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al insertar seccion: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool SeccionRepo::actualizar(PGconn* conn, const Seccion& s) {
    const char* sql = "UPDATE secciones SET nombre=$1, jornada=$2 WHERE id=$3";
    std::string idStr = std::to_string(s.id);
    const char* params[3] = { s.nombre.c_str(), s.jornada.c_str(), idStr.c_str() };

    PGresult* res = PQexecParams(conn, sql, 3, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al actualizar seccion: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool SeccionRepo::eliminar(PGconn* conn, int id) {
    // Antes de eliminar verificamos si la seccion tiene alumnos asignados
    // PQexecParams con un SELECT COUNT para contar asignaciones
    const char* sqlCheck = "SELECT COUNT(*) FROM alumnos_seccion WHERE seccion_id=$1";
    std::string idStr = std::to_string(id);
    const char* params[1] = { idStr.c_str() };

    PGresult* res = PQexecParams(conn, sqlCheck, 1, NULL, params, NULL, NULL, 0);
    // stoi convierte el resultado del COUNT a entero
    int count = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);

    if (count > 0) {
        std::cout << "No se puede eliminar: la seccion tiene " << count << " alumno(s) asignado(s)." << std::endl;
        return false;
    }

    const char* sql = "DELETE FROM secciones WHERE id=$1";
    res = PQexecParams(conn, sql, 1, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al eliminar la seccion: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}