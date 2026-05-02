#include "Conexion.h"
#include <iostream>


PGconn* Conexion::conectar() 
{
	const std::string cadena =
		"host=localhost "
		"port=5432 "
		"dbname=Universidad "
		"user=postgres "
		"password=12345 ";

	PGconn* conn = PQconnectdb(cadena.c_str()); //cadena.c_str() metodo que convierte el string a texto tipo c para la libreria

	if (PQstatus(conn) != CONNECTION_OK)
	{
		std::cerr << "Error de conexion: " << PQerrorMessage(conn) << std::endl;
		PQfinish(conn);
		return nullptr;
	}

	std::cout << "Conexion existosa a la base de datos" << std::endl;
	return conn;
}

void Conexion::cerrar(PGconn* conn) 
{
	if (conn != nullptr) {
		PQfinish(conn);
		std::cout << "Conexion terminada." << std::endl;
	}
}