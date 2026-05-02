#pragma once
#include <libpq-fe.h>

class AlumnoSeccionControl {
public: 
	static void listar(PGconn* conn);
	static void asignar(PGconn* conn);
	static void eliminar(PGconn* conn);
	static void modificar(PGconn* conn);
};