#include "alumnoCurso_repo.h"
#include <iostream>

std::vector<AlumnoCurso> AlumnoCursoRepo::listar(PGconn* conn) {
    std::vector<AlumnoCurso> lista;

    // JOIN para mostrar nombres en lugar de solo IDs
    const char* sql = R"(
        SELECT 
            ac.id,
            ac.alumno_id,
            ac.curso_id,
            a.nombres || ' ' || a.apellidos AS alumno_nombre, 
            c.nombre AS curso_nombre
        FROM alumnos_cursos ac
        JOIN alumnos a ON ac.alumno_id = a.id
        JOIN cursos c ON ac.curso_id = c.id
        ORDER BY ac.id
    )";

    PGresult* res = PQexec(conn, sql);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Error al listar asignaciones: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return lista;
    }

    int filas = PQntuples(res);
    for (int i = 0; i < filas; i++) {
        AlumnoCurso ac;
        ac.id = std::stoi(PQgetvalue(res, i, 0));
        ac.alumno_id = std::stoi(PQgetvalue(res, i, 1));
        ac.curso_id = std::stoi(PQgetvalue(res, i, 2));
        ac.alumno_nombre = PQgetvalue(res, i, 3);
        ac.curso_nombre = PQgetvalue(res, i, 4);
        lista.push_back(ac);
    }

    PQclear(res);
    return lista;
}

bool AlumnoCursoRepo::existeAsignacion(PGconn* conn, int alumno_id, int curso_id) {
    const char* sql = "SELECT COUNT(*) FROM alumnos_cursos WHERE alumno_id=$1 AND curso_id=$2";

    std::string aid = std::to_string(alumno_id);
    std::string cid = std::to_string(curso_id);
    const char* params[2] = { aid.c_str(), cid.c_str() };

    PGresult* res = PQexecParams(conn, sql, 2, NULL, params, NULL, NULL, 0);
    // Si el COUNT devuelve algo mayor a 0, la asignacion ya existe
    int count = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);

    return count > 0;
}

bool AlumnoCursoRepo::asignar(PGconn* conn, int alumno_id, int curso_id) {
    // Validamos antes de intentar insertar
    if (existeAsignacion(conn, alumno_id, curso_id)) {
        std::cout << "Ese alumno ya tiene ese curso asignado." << std::endl;
        return false;
    }

    const char* sql = "INSERT INTO alumnos_cursos (alumno_id, curso_id) VALUES ($1, $2)";
    std::string aid = std::to_string(alumno_id);
    std::string cid = std::to_string(curso_id);
    const char* params[2] = { aid.c_str(), cid.c_str() };

    PGresult* res = PQexecParams(conn, sql, 2, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al asignar curso: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool AlumnoCursoRepo::eliminar(PGconn* conn, int id) {
    const char* sql = "DELETE FROM alumnos_cursos WHERE id=$1";
    std::string idStr = std::to_string(id);
    const char* params[1] = { idStr.c_str() };

    PGresult* res = PQexecParams(conn, sql, 1, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al eliminar asignacion: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}