#include "Alumno_repo.h"
#include <iostream>

//====================
//		Listar
//====================
std::vector<Alumno> AlumnoRepo::listar(PGconn* conn) {

	//Vector a llenar y devolver
	std::vector<Alumno> lista;

	//Query con JOIN para traer cursos y seccion del alumno
	//String_AGG ncion de postgreSQagrupa varios cursos en una sola celda separada por comas
	//Es una fuL
	const char* sql = R"(
		SELECT 
			a.id,
			a.nombres,
			a.apellidos,
			a.carnet,
			COALESCE(STRING_AGG(DISTINCT c.nombre, ', '), 'Sin cursos') AS cursos,
			COALESCE(s.nombre, 'Sin seccion') AS seccion
		FROM alumnos a
		LEFT JOIN alumnos_cursos ac ON a.id = ac.alumno_id
		LEFT JOIN cursos c ON ac.curso_id = c.id
		LEFT JOIN alumnos_seccion ase ON a.id = ase.alumno_id
		LEFT JOIN secciones s ON ase.seccion_id = s.id
		GROUP BY a.id, a.nombres, a.apellidos, a.carnet, s.nombre
		ORDER BY a.id;
	)";

	//Ejecutar el query y guardar resultado
	PGresult* res = PQexec(conn, sql);

	//Verificar que el query esta bien
	if(PQresultStatus(res) != PGRES_TUPLES_OK) 
	{
		std::cerr << "Error al listar alumnos: " << PQerrorMessage(conn) << std::endl;
		PQclear(res);
		return lista; 
	}

	//Devuelve cuantas filas devolvio el SELECT
	int filas = PQntuples(res);

	for (int i = 0; i <  filas; i++)
	{
		Alumno a;

		// PQgetvalue(resultado, fila, columna)
		// El orden de columnas corresponde al orden del SELECT arriba:
		// 0=id, 1=nombres, 2=apellidos, 3=carnet, 4=cursos, 5=seccion
		a.id = std::stoi(PQgetvalue(res, i, 0)); // stoi convierte char* a int
		a.nombres = PQgetvalue(res, i, 1);
		a.apellidos = PQgetvalue(res, i, 2);
		a.carnet = PQgetvalue(res, i, 3);
		a.cursos = PQgetvalue(res, i, 4);
		a.seccion = PQgetvalue(res, i, 5);

		lista.push_back(a); // agrega el alumno al vector
	}
	
	PQclear(res); // libera memoria del resultado
	return lista;
		
}

//======================
//		Insertar
//======================
bool AlumnoRepo::insertar(PGconn* conn, const Alumno& a) {

	// $1, $2, $3 son marcadores de posicion, se reemplazan con paramValues
	const char* sql = "INSERT INTO alumnos (nombres, apellidos, carnet) VALUES ($1, $2, $3)";

	// Array de char* con los valores a sustituir en orden
	// c_str() convierte std::string a char* que es lo que libpq necesita
	const char* paramValues[3] = {
		a.nombres.c_str(),
		a.apellidos.c_str(),
		a.carnet.c_str()
	};

	// 3 = cantidad de parametros
	// Los NULL son para tipos y longitudes, libpq los deduce automaticamente
	// El 0 final indica que los valores son texto (no binario)
	PGresult* res = PQexecParams(conn, sql, 3, NULL, paramValues, NULL, NULL, 0);

	if (PQresultStatus(res) != PGRES_COMMAND_OK) {
		std::cerr << "Error al insertar alumno: " << PQerrorMessage(conn) << std::endl;
		PQclear(res);
		return false;
	}

	PQclear(res);
	return true;
}

//======================
//		Actualizar
//======================
bool AlumnoRepo::actualizar(PGconn* conn, const Alumno& a) {

	const char* sql = "UPDATE alumnos SET nombres=$1, apellidos=$2, carnet=$3 WHERE id=$4";

	// Necesitamos pasar el id como string porque paramValues es char*
	std::string idStr = std::to_string(a.id);

	const char* paramValues[4] = {
		a.nombres.c_str(),
		a.apellidos.c_str(),
		a.carnet.c_str(),
		idStr.c_str()   // el id convertido a string
	};

	PGresult* res = PQexecParams(conn, sql, 4, NULL, paramValues, NULL, NULL, 0);

	if (PQresultStatus(res) != PGRES_COMMAND_OK) {
		std::cerr << "Error al actualizar alumno: " << PQerrorMessage(conn) << std::endl;
		PQclear(res);
		return false;
	}

	PQclear(res);
	return true;
}
//======================
//		Eliminar
//======================
bool AlumnoRepo::eliminar(PGconn* conn, int id) {
	std::string idStr = std::to_string(id);
	const char* params[1] = { idStr.c_str() };

	// Eliminamos asignaciones primero para no violar llaves foraneas
	PGresult* r1 = PQexecParams(conn, "DELETE FROM alumnos_cursos WHERE alumno_id=$1", 1, NULL, params, NULL, NULL, 0);
	PQclear(r1);

	PGresult* r2 = PQexecParams(conn, "DELETE FROM alumnos_seccion WHERE alumno_id=$1", 1, NULL, params, NULL, NULL, 0);
	PQclear(r2);

	// Ahora si eliminamos al alumno
	PGresult* res = PQexecParams(conn, "DELETE FROM alumnos WHERE id=$1", 1, NULL, params, NULL, NULL, 0);

	if (PQresultStatus(res) != PGRES_COMMAND_OK) {
		std::cerr << "Error al eliminar alumno: " << PQerrorMessage(conn) << std::endl;
		PQclear(res);
		return false;
	}

	PQclear(res);
	return true;
}