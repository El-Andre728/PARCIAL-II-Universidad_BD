#include "curso_repo.h"
#include <iostream>

std::vector<Curso> CursoRepo::listar(PGconn* conn) {
    std::vector<Curso> lista;

    // Query simple, cursos no tiene JOINs necesarios para el listado
    PGresult* res = PQexec(conn, "SELECT id, nombre, codigo FROM cursos ORDER BY id");

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Error al listar cursos: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return lista;
    }

    int filas = PQntuples(res);
    for (int i = 0; i < filas; i++) {
        Curso c;
        c.id = std::stoi(PQgetvalue(res, i, 0));
        c.nombre = PQgetvalue(res, i, 1);
        c.codigo = PQgetvalue(res, i, 2);
        lista.push_back(c);
    }

    PQclear(res);
    return lista;
}

bool CursoRepo::insertar(PGconn* conn, const Curso& c) {
    const char* sql = "INSERT INTO cursos (nombre, codigo) VALUES ($1, $2)";
    const char* params[2] = { c.nombre.c_str(), c.codigo.c_str() };

    PGresult* res = PQexecParams(conn, sql, 2, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al insertar curso: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool CursoRepo::actualizar(PGconn* conn, const Curso& c) {
    const char* sql = "UPDATE cursos SET nombre=$1, codigo=$2 WHERE id=$3";
    std::string idStr = std::to_string(c.id);
    const char* params[3] = { c.nombre.c_str(), c.codigo.c_str(), idStr.c_str() };

    PGresult* res = PQexecParams(conn, sql, 3, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al actualizar curso: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool CursoRepo::eliminar(PGconn* conn, int id) {
    // Antes de eliminar verificamos si el curso tiene alumnos asignados
    // PQexecParams con un SELECT COUNT para contar asignaciones
    const char* sqlCheck = "SELECT COUNT(*) FROM alumnos_cursos WHERE curso_id=$1";
    std::string idStr = std::to_string(id);
    const char* params[1] = { idStr.c_str() };

    PGresult* res = PQexecParams(conn, sqlCheck, 1, NULL, params, NULL, NULL, 0);
    // stoi convierte el resultado del COUNT a entero
    int count = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);

    if (count > 0) {
        std::cout << "No se puede eliminar: el curso tiene " << count << " alumno(s) asignado(s)." << std::endl;
        return false;
    }

    const char* sql = "DELETE FROM cursos WHERE id=$1";
    res = PQexecParams(conn, sql, 1, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al eliminar curso: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}