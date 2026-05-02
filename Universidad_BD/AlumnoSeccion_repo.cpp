#include "AlumnoSeccion_repo.h"
#include <iostream>

std::vector<AlumnoSeccion> AlumnoSeccionRepo::listar(PGconn* conn) {
    std::vector<AlumnoSeccion> lista;

    // JOIN para mostrar nombres en lugar de solo IDs
    const char* sql = R"(
        SELECT 
            ase.id,
            ase.alumno_id,
            ase.seccion_id,
            a.nombres || ' ' || a.apellidos AS alumno_nombre,
            s.nombre AS seccion_nombre
        FROM alumnos_seccion ase
        JOIN alumnos a ON ase.alumno_id = a.id
        JOIN secciones s ON ase.seccion_id = s.id
        ORDER BY ase.id
    )";

    PGresult* res = PQexec(conn, sql);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        std::cerr << "Error al listar asignaciones: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return lista;
    }

    int filas = PQntuples(res);
    for (int i = 0; i < filas; i++) {
        AlumnoSeccion ac;
        ac.id = std::stoi(PQgetvalue(res, i, 0));
        ac.alumno_id = std::stoi(PQgetvalue(res, i, 1));
        ac.seccion_id = std::stoi(PQgetvalue(res, i, 2));
        ac.alumno_nombre = PQgetvalue(res, i, 3);
        ac.seccion_nombre = PQgetvalue(res, i, 4);
        lista.push_back(ac);
    }

    PQclear(res);
    return lista;
}

bool AlumnoSeccionRepo::asignar(PGconn* conn, int alumno_id, int seccion_id) {
    // Validamos antes de intentar insertar
    if (existeSeccion(conn, alumno_id)){
        std::cout << "Ese alumno ya tiene seccion asignada." << std::endl;
        return false;
    }

    const char* sql = "INSERT INTO alumnos_seccion (alumno_id, seccion_id) VALUES ($1, $2)";
    std::string aid = std::to_string(alumno_id);
    std::string sid = std::to_string(seccion_id);
    const char* params[2] = { aid.c_str(), sid.c_str() };

    PGresult* res = PQexecParams(conn, sql, 2, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al asignar seccion: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }

    PQclear(res);
    return true;
}

bool AlumnoSeccionRepo::modificar(PGconn* conn, int alumno_id, int seccion_id) {
    const char* sql = "UPDATE alumnos_seccion SET seccion_id=$1 WHERE alumno_id=$2";
    std::string aid = std::to_string(alumno_id);
    std::string sid = std::to_string(seccion_id);
    const char* params[2] = { aid.c_str(), sid.c_str() };

    PGresult* res = PQexecParams(conn, sql, 2, NULL, params, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        std::cerr << "Error al modificar seccion: " << PQerrorMessage(conn) << std::endl;
        PQclear(res);
        return false;
    }
    PQclear(res);
    return true;
}

bool AlumnoSeccionRepo::eliminar(PGconn* conn, int id) {
    const char* sql = "DELETE FROM alumnos_seccion WHERE id=$1";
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

bool AlumnoSeccionRepo::existeSeccion(PGconn* conn, int alumno_id) {
    const char* sql = "SELECT COUNT(*) FROM alumnos_seccion WHERE alumno_id=$1";

    std::string aid = std::to_string(alumno_id);
    const char* params[1] = { aid.c_str() };
    PGresult* res = PQexecParams(conn, sql, 1, NULL, params, NULL, NULL, 0);
    //Si el COUNT devuelve algo mayor a 0, la seccion existe
    int count = std::stoi(PQgetvalue(res, 0, 0));
    PQclear(res);

    return count > 0;
}