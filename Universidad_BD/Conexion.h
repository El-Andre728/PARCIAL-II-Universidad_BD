#pragma once
#include <libpq-fe.h> //Esta libreria es para la conexion a la base de datos PostgreSQL
#include <string>

class Conexion {
public:
	static PGconn* conectar(); //PGconn es un tipo de dato que representa una conexión a la base de datos PostgreSQL
	static void cerrar(PGconn* conn); // Esta funcion cierra la conexion a la base de datos PostgreSQL
};
